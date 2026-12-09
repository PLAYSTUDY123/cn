// Experiment 10a: TCP Say Hello (Client)
// Windows: g++ exp10a_tcp_hello_client.cpp -lws2_32 -o client
#include <iostream>
#include <cstring>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in srv{};
    srv.sin_family = AF_INET;
    srv.sin_addr.s_addr = inet_addr("127.0.0.1");
    srv.sin_port = htons(8080);

    if (connect(sock, (sockaddr*)&srv, sizeof(srv)) < 0) {
        cout << "Connection failed!\n";
        return 1;
    }

    const char* msg = "Hello from Client!";
    send(sock, msg, strlen(msg), 0);

    char buf[1024] = {0};
    int n = recv(sock, buf, sizeof(buf) - 1, 0);
    if (n > 0) cout << "Server says: " << buf << "\n";

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Initialize the network socket subsystem and create a TCP stream socket.
2. Specify the server's IPv4 address (127.0.0.1 for local testing) and port 8080.
3. Initiate a TCP connection to the server; abort with an error if the server is
   unreachable.
4. Transmit the client's greeting ("Hello from Client!") to the server.
5. Wait for the server's greeting reply and print it to the console.
6. Close the socket and clean up network resources.

================================================================================
EXPLANATION
================================================================================
This client connects to the TCP Hello server on port 8080, exchanges greetings,
and cleanly closes the connection.

1. Active Connection (`connect`):
   After `WSAStartup` and `socket(AF_INET, SOCK_STREAM, 0)`, the client fills
   `sockaddr_in srv` with `AF_INET`, `inet_addr("127.0.0.1")` (replace with the
   server machine's IP for two-PC testing), and `htons(8080)`. Unlike a server,
   a client does not need `bind()` or `listen()`—`connect()` triggers the OS to
   assign an ephemeral source port and initiate the TCP 3-way handshake. If the
   server isn't running yet, `connect()` returns `< 0` and the program exits.

2. Coordinated Send/Receive & Cleanup:
   Because the server waits in `recv()` immediately after `accept()`, the client
   calls `send()` first to transmit `"Hello from Client!"` and then blocks in
   `recv()` until `"Hello from Server!"` arrives. `closesocket(sock)` sends a
   TCP `FIN` packet and `WSACleanup()` releases Winsock.
================================================================================
*/
