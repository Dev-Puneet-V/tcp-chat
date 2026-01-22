/*
 * ============================================================================
 *                         CLIENT.CPP - TCP Chat Client
 * ============================================================================
 * 
 * This client follows the classic TCP socket lifecycle for a client:
 * socket() -> connect() -> send() / recv() -> close()
 */

#include "common.hpp"
#include <atomic>

std::atomic<bool> running{true};

/*
 * receive_thread()
 * ----------------
 * This function runs in a separate thread. Its ONLY job is to wait for
 * incoming messages from the server and print them.
 * 
 * Why a separate thread?
 * If we didn't have this, we wouldn't see other people's messages while
 * we are waiting at the terminal for the user to type something.
 */
void receive_thread(socket_t sock) {
    char buffer[BUFFER_SIZE];
    
    while (running) {
        memset(buffer, 0, BUFFER_SIZE);
        
        // recv() blocks until data arrives from the server.
        int bytes_received = recv(sock, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytes_received <= 0) {
            // Server disconnected or error
            std::cout << "\n[INFO] Disconnected from server." << std::endl;
            running = false;
            break;
        }
        
        // Print the message received from the server
        std::cout << "\r" << buffer << std::endl;
        std::cout << "> " << std::flush; // Reprint the prompt
    }
}

int main() {
    // 1. Platform-specific socket initialization
    if (!initializeSockets()) {
        return 1;
    }

    /*
     * 2. CREATE THE SOCKET
     * --------------------
     * socket(domain, type, protocol)
     * - AF_INET: IPv4
     * - SOCK_STREAM: TCP
     */
    socket_t sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET_VALUE) {
        std::cerr << "Could not create socket!" << std::endl;
        cleanupSockets();
        return 1;
    }

    /*
     * 3. PREPARE SERVER ADDRESS
     * -------------------------
     * We want to connect to "127.0.0.1" (localhost) on the chat port.
     */
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    // Convert the IP address from text "127.0.0.1" to binary format
    // inet_pton = "Internet Presentation to Network"
    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        std::cerr << "Invalid address or address not supported." << std::endl;
        CLOSE_SOCKET(sock);
        cleanupSockets();
        return 1;
    }

    /*
     * 4. CONNECT TO SERVER
     * --------------------
     * This initiates the 3-way handshake.
     */
    std::cout << "Connecting to server..." << std::endl;
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Connection failed! Is the server running?" << std::endl;
        CLOSE_SOCKET(sock);
        cleanupSockets();
        return 1;
    }

    std::cout << "Connected!" << std::endl;

    /*
     * 5. HANDLE USERNAME SETUP
     * ------------------------
     * The server asks for a username first.
     */
    char buffer[BUFFER_SIZE];
    int bytes_received = recv(sock, buffer, BUFFER_SIZE - 1, 0);
    if (bytes_received > 0) {
        buffer[bytes_received] = '\0';
        std::cout << buffer; // Prints "Please enter your username: "
    }

    std::string username;
    std::getline(std::cin, username);
    send(sock, username.c_str(), (int)username.size(), 0);

    /*
     * 6. START RECEIVE THREAD
     * -----------------------
     * This allows us to receive messages while we are typing.
     */
    std::thread t(receive_thread, sock);
    t.detach();

    /*
     * 7. MAIN SEND LOOP
     * ------------------
     * This part of the program waits for user input and sends it to the server.
     */
    std::string message;
    while (running) {
        std::cout << "> " << std::flush;
        std::getline(std::cin, message);
        
        if (message == "exit" || !running) {
            running = false;
            break;
        }

        if (!message.empty()) {
            // Send our message to the server
            // send(socket, data, length, flags)
            if (send(sock, message.c_str(), (int)message.size(), 0) < 0) {
                std::cerr << "Send failed!" << std::endl;
                break;
            }
        }
    }

    // cleanup
    CLOSE_SOCKET(sock);
    cleanupSockets();
    std::cout << "Goodbye!" << std::endl;

    return 0;
}
