// Experiment 10a: TCP Say Hello (Server)
// Windows: g++ exp10a_tcp_hello_server.cpp -lws2_32 -o server
#include <iostream>
#include <cstring>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    int srv = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    bind(srv, (sockaddr*)&addr, sizeof(addr));
    listen(srv, 1);
    cout << "TCP Server waiting on port 8080...\n";

    int cli = accept(srv, NULL, NULL);
    char buf[1024] = {0};
    int n = recv(cli, buf, sizeof(buf) - 1, 0);
    if (n > 0) cout << "Client says: " << buf << "\n";

    const char* reply = "Hello from Server!";
    send(cli, reply, strlen(reply), 0);

    closesocket(cli);
    closesocket(srv);
    WSACleanup();
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Initialize the network socket subsystem and create a stream (TCP) socket.
2. Bind the socket to all local network interfaces on port 8080 and start
   listening for incoming connection requests.
3. Accept a client connection (completing the TCP three-way handshake).
4. Receive the greeting message from the connected client and display it.
5. Send back a greeting reply ("Hello from Server!") over the same connection.
6. Close both the client session socket and the listening socket, then shut down
   the socket subsystem.

================================================================================
EXPLANATION
================================================================================
This program implements the server half of a minimal TCP "Say Hello" exchange
using standard Berkeley socket primitives on Windows (Winsock2).

1. Winsock & Passive Listening Socket:
   `WSAStartup(MAKEWORD(2, 2), &wsa)` loads Windows Sockets v2.2. Calling
   `socket(AF_INET, SOCK_STREAM, 0)` allocates an IPv4 TCP socket (`srv`).
   Filling `sockaddr_in addr` with `INADDR_ANY` allows connections from either
   localhost (`127.0.0.1`) or another PC on the LAN, while `htons(8080)` converts
   port 8080 from host byte order to big-endian network byte order.

2. Bind, Listen, and Accept:
   `bind()` attaches `srv` to port 8080, and `listen(srv, 1)` places it in
   passive listening mode. `accept()` pauses execution until a client calls
   `connect()` and finishes the TCP SYN / SYN-ACK / ACK handshake, returning a
   separate connected socket `cli` dedicated to communicating with that client.

3. Exchanging Hellos & Teardown:
   `recv(cli, buf, sizeof(buf) - 1, 0)` leaves 1 byte free for the null terminator
   (because `buf` was zero-initialized `{0}`), safely prints the client's string,
   and `send()` writes `"Hello from Server!"` back across the connection. Closing
   `cli` and `srv` triggers the TCP `FIN` teardown seen in Wireshark.
================================================================================
*/
