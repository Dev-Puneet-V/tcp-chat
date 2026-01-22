/*
 * ============================================================================
 *                         SERVER.CPP - TCP Chat Server
 * ============================================================================
 * 
 * This server follows the classic TCP socket lifecycle:
 * socket() -> bind() -> listen() -> accept() -> recv() / send() -> close()
 */

#include "common.hpp"
#include <map>
#include <algorithm>

// Structure to hold information about a connected client
struct ClientInfo {
    socket_t socket;
    std::string username;
};

// Global variables (protected by mutex)
std::vector<ClientInfo> clients;
std::mutex clients_mutex;
std::atomic<bool> running{true};

/*
 * broadcast()
 * ----------
 * Sends a message to all connected clients except the sender.
 * 
 * Why a mutex?
 * Since multiple threads (one per client) might try to message everyone
 * at once, or a new client might join while we are broadcasting, we need
 * to "lock" the clients vector to prevent crashes or data corruption.
 */
void broadcast(const std::string& message, socket_t sender_fd) {
    std::lock_guard<std::mutex> lock(clients_mutex);
    
    for (const auto& client : clients) {
        if (client.socket != sender_fd) {
            // send() returns the number of bytes sent, or -1 on error.
            // We cast BUFFER_SIZE to int for Windows compatibility.
            send(client.socket, message.c_str(), (int)message.size(), 0);
        }
    }
}

/*
 * handle_client()
 * ---------------
 * This function runs in a separate thread for EACH connected client.
 * It waits for messages (recv) and handles them.
 */
void handle_client(socket_t client_socket) {
    char buffer[BUFFER_SIZE];
    std::string username;

    // 1. Initial greeting and username setup
    std::string welcome = "Welcome to TCP Chat! Please enter your username: ";
    send(client_socket, welcome.c_str(), (int)welcome.size(), 0);

    // recv() is a BLOCKING call. It waits until data arrives from the client.
    int bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
    if (bytes_received <= 0) {
        CLOSE_SOCKET(client_socket);
        return;
    }
    
    buffer[bytes_received] = '\0';
    username = std::string(buffer);
    // Remove newline characters if any
    username.erase(std::remove(username.begin(), username.end(), '\r'), username.end());
    username.erase(std::remove(username.begin(), username.end(), '\n'), username.end());

    {
        std::lock_guard<std::mutex> lock(clients_mutex);
        clients.push_back({client_socket, username});
    }

    std::string join_msg = "[SERVER] " + username + " has joined the chat.";
    std::cout << join_msg << std::endl;
    broadcast(join_msg, client_socket);

    // 2. Main message loop
    while (running) {
        // Clear buffer before each receive
        memset(buffer, 0, BUFFER_SIZE);
        
        // Wait for a message
        bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);

        if (bytes_received <= 0) {
            // Client closed connection or an error occurred
            break;
        }

        std::string msg = "[" + username + "]: " + std::string(buffer);
        std::cout << msg << std::endl;
        broadcast(msg, client_socket);
    }

    // 3. Cleanup on disconnect
    {
        std::lock_guard<std::mutex> lock(clients_mutex);
        clients.erase(
            std::remove_if(clients.begin(), clients.end(), 
                [client_socket](const ClientInfo& c) { return c.socket == client_socket; }),
            clients.end()
        );
    }

    std::string leave_msg = "[SERVER] " + username + " has left the chat.";
    std::cout << leave_msg << std::endl;
    broadcast(leave_msg, INVALID_SOCKET_VALUE);

    CLOSE_SOCKET(client_socket);
}

int main() {
    // 1. Platform-specific socket initialization (only needed for Windows)
    if (!initializeSockets()) {
        return 1;
    }

    /*
     * 2. CREATE THE SOCKET
     * --------------------
     * socket(domain, type, protocol)
     * - AF_INET: Use IPv4 addresses (e.g., 127.0.0.1)
     * - SOCK_STREAM: Use TCP (reliable, connection-oriented)
     * - 0: Default protocol for TCP (IPPROTO_TCP)
     */
    socket_t server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == INVALID_SOCKET_VALUE) {
        std::cerr << "Could not create socket!" << std::endl;
        cleanupSockets();
        return 1;
    }

    /*
     * 3. PREPARE ADDRESS STRUCTURE
     * ----------------------------
     * We need to tell the OS which IP and Port to listen on.
     */
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;         // IPv4
    server_addr.sin_port = htons(PORT);       // Port (htons converts to "network byte order")
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on ALL available network cards

    /*
     * 4. BIND THE SOCKET
     * ------------------
     * This "claims" the port for our application.
     */
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Bind failed! Port " << PORT << " might be in use." << std::endl;
        CLOSE_SOCKET(server_fd);
        cleanupSockets();
        return 1;
    }

    /*
     * 5. START LISTENING
     * ------------------
     * This tells the OS to start queuing incoming connection requests.
     * SOMAXCONN is the maximum length of the queue of pending connections.
     */
    if (listen(server_fd, SOMAXCONN) < 0) {
        std::cerr << "Listen failed!" << std::endl;
        CLOSE_SOCKET(server_fd);
        cleanupSockets();
        return 1;
    }

    std::cout << "========================================" << std::endl;
    std::cout << "      TCP CHAT SERVER STARTED           " << std::endl;
    std::cout << "      Listening on port: " << PORT      << std::endl;
    std::cout << "========================================" << std::endl;

    /*
     * 6. ACCEPT LOOP
     * --------------
     * The server stays here, waiting for people to connect.
     */
    while (running) {
        sockaddr_in client_addr;
        int addr_len = sizeof(client_addr);
        
        /*
         * accept() is a BLOCKING call.
         * When a client connects, it returns a NEW socket just for that client.
         * The original 'server_fd' remains open to listen for more people.
         */
        socket_t client_socket = accept(server_fd, (struct sockaddr*)&client_addr, (socklen_t*)&addr_len);
        
        if (client_socket == INVALID_SOCKET_VALUE) {
            if (running) std::cerr << "Accept failed!" << std::endl;
            continue;
        }

        // Get the client's IP address as a string for logging
        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
        std::cout << "[NEW CONNECTION] Connected from: " << client_ip << std::endl;

        // Start a new thread to talk to this client so main loop can continue accepting
        std::thread t(handle_client, client_socket);
        t.detach(); // Let the thread run independently
    }

    // Cleanup
    CLOSE_SOCKET(server_fd);
    cleanupSockets();

    return 0;
}
