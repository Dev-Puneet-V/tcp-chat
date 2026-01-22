/*
 * ============================================================================
 *                         COMMON.HPP - Shared Definitions
 * ============================================================================
 * 
 * This header contains constants and platform-specific includes that both
 * the server and client need.
 * 
 * WHY PLATFORM-SPECIFIC CODE?
 * ---------------------------
 * Sockets work differently on Windows vs Unix (Linux/Mac):
 * 
 * - Windows: Uses "Winsock" library (ws2_32.dll)
 *   - Must call WSAStartup() before using sockets
 *   - Must call WSACleanup() when done
 *   - Uses closesocket() to close sockets
 *   - Socket type is SOCKET (an unsigned int)
 * 
 * - Unix: Sockets are built into the OS
 *   - No startup/cleanup needed
 *   - Uses close() to close sockets (like files!)
 *   - Socket type is int
 * 
 * This header uses #ifdef to include the right libraries for each platform.
 */

#ifndef COMMON_HPP
#define COMMON_HPP

// ============================================================================
//                         PLATFORM DETECTION
// ============================================================================

#ifdef _WIN32
    // -------------------------------------------------------------------------
    // WINDOWS INCLUDES
    // -------------------------------------------------------------------------
    
    // Prevent winsock.h (old) from being included by windows.h
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    
    #include <winsock2.h>   // Core Winsock functions (socket, bind, listen, etc.)
    #include <ws2tcpip.h>   // TCP/IP specific functions (inet_pton, etc.)
    
    // Tell the linker to link against the Winsock library
    #pragma comment(lib, "ws2_32.lib")
    
    // Make socket type consistent across platforms
    typedef SOCKET socket_t;
    #define INVALID_SOCKET_VALUE INVALID_SOCKET
    #define CLOSE_SOCKET(s) closesocket(s)
    
#else
    // -------------------------------------------------------------------------
    // UNIX (Linux/Mac) INCLUDES
    // -------------------------------------------------------------------------
    
    #include <sys/socket.h>  // Core socket functions
    #include <netinet/in.h>  // sockaddr_in structure for IPv4
    #include <arpa/inet.h>   // inet_pton, inet_ntoa
    #include <unistd.h>      // close()
    
    // Make socket type consistent across platforms
    typedef int socket_t;
    #define INVALID_SOCKET_VALUE (-1)
    #define CLOSE_SOCKET(s) close(s)
    
#endif

// ============================================================================
//                         COMMON INCLUDES
// ============================================================================

#include <iostream>      // std::cout, std::cin
#include <string>        // std::string
#include <cstring>       // memset, strlen
#include <thread>        // std::thread for handling multiple clients
#include <vector>        // std::vector to store client connections
#include <mutex>         // std::mutex for thread-safe access to shared data
#include <atomic>        // std::atomic for thread-safe flags

// ============================================================================
//                         CONSTANTS
// ============================================================================

/*
 * PORT NUMBER
 * -----------
 * A port is like an apartment number in a building (the building = your IP).
 * 
 * Port ranges:
 * - 0-1023: "Well-known" ports (reserved for system services like HTTP:80)
 * - 1024-49151: "Registered" ports (can be used by applications)
 * - 49152-65535: "Dynamic" ports (temporary, assigned by OS)
 * 
 * We use 8080 because:
 * - It's above 1024 (doesn't need admin/root privileges)
 * - It's commonly used for development servers
 * - It's easy to remember (HTTP is 80, so 8080 = "alternative HTTP")
 */
constexpr int PORT = 8080;

/*
 * BUFFER SIZE
 * -----------
 * This is how many bytes we read/write at a time.
 * 
 * Why 4096?
 * - It's a common page size in memory (efficient)
 * - Big enough for most chat messages
 * - Small enough to not waste memory
 * 
 * If a message is bigger than this, we'd need to read multiple times.
 * For a simple chat, this is fine.
 */
constexpr int BUFFER_SIZE = 4096;

/*
 * MAXIMUM CLIENTS
 * ---------------
 * How many simultaneous connections the server can handle.
 * Each client needs a thread, so this also limits memory usage.
 */
constexpr int MAX_CLIENTS = 10;

// ============================================================================
//                         PLATFORM-SPECIFIC HELPERS
// ============================================================================

#ifdef _WIN32

/*
 * initializeSockets()
 * -------------------
 * Windows requires explicit initialization of the Winsock library.
 * 
 * WSAStartup() parameters:
 * - MAKEWORD(2, 2): Request Winsock version 2.2 (most recent stable)
 * - &wsaData: Output structure with implementation details
 * 
 * Returns: true if successful, false otherwise
 */
inline bool initializeSockets() {
    WSADATA wsaData;
    
    // Request Winsock 2.2
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    
    if (result != 0) {
        std::cerr << "WSAStartup failed with error: " << result << std::endl;
        return false;
    }
    
    return true;
}

/*
 * cleanupSockets()
 * ----------------
 * Windows requires explicit cleanup of Winsock resources.
 * Call this when your program is done using sockets.
 */
inline void cleanupSockets() {
    WSACleanup();
}

#else

// Unix doesn't need initialization/cleanup
inline bool initializeSockets() { return true; }
inline void cleanupSockets() {}

#endif

#endif // COMMON_HPP
