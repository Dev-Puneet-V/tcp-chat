# 🚀 Networking & C++ Mastery Track

This roadmap is designed to take you from a C++ beginner to someone who deeply understands how the internet works by building increasingly complex "systems."

---

## Phase 1: The Logic of Protocols (Current)
*Goal: Move beyond raw strings and learn to structure communication.*

**The Problem to Solve:**
Currently, everything is just text. If someone types "Hello", it's a message. But how do you send a "command" like `/private Puneet Hello`?

- [ ] **Challenge 1.1: Command Parsing.** Implement commands (`/nick`, `/list`, `/quit`).
- [ ] **Challenge 1.2: Message Types.** Create a "Header" (e.g., first 4 bytes indicate the message type/length).
- **C++ Concepts:** `std::string_view`, `std::stringstream`, basic string parsing.

---

## Phase 2: Binary Data & File Transfer
*Goal: Learn how files, images, and data structures are sent over the wire.*

**The Problem to Solve:**
TCP is a "stream." If you send two 1KB files back-to-back, the server sees one 2KB blob. How do you separate them?

- [ ] **Challenge 2.1: Image Transfer.** Build a tool to send a `.jpg` or `.png` from client to server.
- [ ] **Challenge 2.2: Serialization.** Learn to send a C++ `struct` over the network (Endianness matters!).
- **C++ Concepts:** `std::vector<char>`, `reinterpret_cast`, Binary I/O (`std::ifstream`).

---

## Phase 3: High Performance (Non-Blocking I/O)
*Goal: Scale your server to handle 1,000s of clients without 1,000 threads.*

**The Problem to Solve:**
Threads are heavy. On Windows, 1,000 threads will crash most beginner apps. Professional servers use "Multiplexing."

- [ ] **Challenge 3.1: The `select()` or `poll()` loop.** Rewrite the server to use only **one thread** for all clients.
- [ ] **Challenge 3.2: Partial Sends/Recvs.** Handle the "Short Read" problem (when the network only gives you half a message).
- **C++ Concepts:** Non-blocking sockets (`fcntl` or `ioctlsocket`), Event loops.

---

## Phase 4: Reliability over Chaos (The UDP Challenge)
*Goal: Understand why TCP exists by re-implementing it.*

**The Problem to Solve:**
UDP is like throwing letters into the wind. They might get lost or arrive out of order.

- [ ] **Challenge 4.1: The Echo UDP.** Create a simple UDP server.
- [ ] **Challenge 4.2: "Reliable" UDP.** Implement your own "Acknowledgment" (ACK) system. If the client doesn't get an ACK, it resends.
- **Networking Concepts:** Sequence numbers, Stop-and-wait ARQ, Timeouts.

---

## Phase 5: Building the Web
*Goal: Understand the protocols that run the world.*

- [ ] **Challenge 5.1: HTTP/1.1 Server.** Build a server that can serve a real `.html` page to a Chrome/Edge browser.
- [ ] **Challenge 5.2: Simple Proxy.** Build a server that sits in the middle and forwards messages.
- **Networking Concepts:** HTTP Verbs (GET/POST), MIME Types, Proxies.

---

### 💡 Pro Tip for Fundamentals
Whenever we build a new feature, ask: 
1. "What happens if the network cable is pulled?"
2. "What happens if someone sends 1GB of garbage data?"

*Solving these "evil" questions is how you become a great engineer.*
