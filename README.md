# TCP Chat Application (C++)

A robust, multi-client, cross-platform TCP chat application built from scratch to learn computer networking fundamentals.

## 🚀 Overview
This project demonstrates how data flows between computers over a network using **TCP Sockets**. It consists of two parts:
1. **Server**: Listens for connections, manages multiple clients, and broadcasts messages.
2. **Client**: Connects to the server, sends messages, and receives messages from others.

## 📚 Networking Concepts Learned
- **TCP (Transmission Control Protocol)**: A reliable, connection-oriented protocol that ensures messages arrive in the correct order without data loss.
- **Sockets**: The programming interface (API) that allows applications to talk to the network.
- **Ports & IP Addresses**: IP identifies the machine; Port identifies the specific application (we use **8080**).
- **Blocking I/O**: Calls like `recv()` and `accept()` pause the program until something happens.
- **Multi-threading**: Used to handle multiple clients simultaneously without freezing the server.

## 🛠️ Build Instructions
This project uses **CMake** to handle cross-platform building.

```powershell
# 1. Create a build directory and configure
cmake -B build -S .

# 2. Build the project
cmake --build build
```

The executables will be located in:
- Windows: `build/Debug/server.exe` and `build/Debug/client.exe`
- Unix: `build/server` and `build/client`

## 🏃 How to Run
1. **Start the Server** (Must be running first):
   ```powershell
   ./build/Debug/server.exe
   ```
2. **Start multiple Clients**:
   Open new terminals for each client and run:
   ```powershell
   ./build/Debug/client.exe
   ```
3. **Chat**:
   Follow the prompts to enter a username and start messaging!

## 📂 Project Structure
- `include/common.hpp`: Platform-specific networking setup and shared constants.
- `src/server.cpp`: Multi-threaded server logic (`socket`, `bind`, `listen`, `accept`, `recv`).
- `src/client.cpp`: Multi-threaded client logic (`socket`, `connect`, `send`, `recv`).
- `CMakeLists.txt`: Build system configuration.