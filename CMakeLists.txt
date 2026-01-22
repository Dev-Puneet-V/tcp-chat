cmake_minimum_required(VERSION 3.10)

# ============================================================================
#                         PROJECT CONFIGURATION
# ============================================================================
# 
# CMake is a build system generator. Instead of writing Makefiles manually,
# we describe what we want to build, and CMake creates the appropriate build
# files for our platform (Makefiles on Linux, Visual Studio projects on Windows).

project(tcp-chat VERSION 1.0 LANGUAGES CXX)

# Use C++17 standard (for std::optional, structured bindings, etc.)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============================================================================
#                         INCLUDE DIRECTORIES
# ============================================================================

# Tell the compiler where to find our header files
include_directories(${CMAKE_SOURCE_DIR}/include)

# ============================================================================
#                         EXECUTABLES
# ============================================================================

# Create the server executable from server.cpp
add_executable(server src/server.cpp)

# Create the client executable from client.cpp
add_executable(client src/client.cpp)

# ============================================================================
#                         PLATFORM-SPECIFIC LINKING
# ============================================================================

if(WIN32)
    # Windows: Link against Winsock library for socket functions
    # ws2_32 = Winsock 2 (32-bit compatible)
    target_link_libraries(server ws2_32)
    target_link_libraries(client ws2_32)
else()
    # Unix: Link against pthread for multi-threading
    # (On Unix, sockets are built-in, but threads need pthreads)
    find_package(Threads REQUIRED)
    target_link_libraries(server Threads::Threads)
    target_link_libraries(client Threads::Threads)
endif()
