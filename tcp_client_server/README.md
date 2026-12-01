## Usage

### 1. Compile

**Server (macOS/Linux):**
```bash
cc server.c -o server
```

**Client (Linux/macOS):**
```bash
cc client.c -o client
```

### 2. Start the server

Run the server with a port number:

```bash
./server 8888
```

### 3. Connect using the client

Provide the server's IPv4 address, port, and message:

```bash
./client <SERVER_IP> <PORT> "<MESSAGE>"
```

Example:

```bash
./client 192.168.1.100 8888 "Hello from the client!"
```

### Requirements
- A C compiler (GCC or Clang).
- Two machines connected to the same network, or a reachable server.
- The server's IPv4 address and listening port.

**Note:** The current implementation handles one client connection before shutting down.
