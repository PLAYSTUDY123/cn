// Experiment 19: UDP Multithreaded Chat (Client)
// Windows: g++ exp19_udp_chat_client.cpp -lws2_32 -o client
#include <iostream>
#include <string>
#include <process.h>
#include <winsock2.h>
using namespace std;

void receiveLoop(void* arg) {
    int sock = *(int*)arg;
    char buf[1024];
    sockaddr_in from{};
    int len = sizeof(from);
    while (true) {
        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&from, &len);
        if (n <= 0) break;
        buf[n] = '\0';
        cout << "\nServer: " << buf << "\nYou: " << flush;
    }
}

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in srv{};
    srv.sin_family = AF_INET;
    srv.sin_addr.s_addr = inet_addr("127.0.0.1");
    srv.sin_port = htons(8087);

    // Bind local ephemeral port so receiveLoop can listen immediately
    sockaddr_in local{};
    local.sin_family = AF_INET;
    local.sin_addr.s_addr = INADDR_ANY;
    local.sin_port = 0;
    bind(sock, (sockaddr*)&local, sizeof(local));

    cout << "UDP Chat Client ready! Type messages (type 'exit' to quit).\n";

    _beginthread(receiveLoop, 0, &sock);

    string msg;
    while (true) {
        cout << "You: ";
        getline(cin, msg);
        if (msg == "exit") break;
        sendto(sock, msg.c_str(), (int)msg.size(), 0, (sockaddr*)&srv, sizeof(srv));
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
Background Receive Task (socket):
    Loop forever:
        Wait for an incoming UDP datagram from the server.
        If socket error, exit loop.
        Null-terminate the message, display "Server: <msg>", and flush "You: ".

Main Execution Flow:
1. Initialize the network socket subsystem and create a UDP socket.
2. Set the server's destination address (127.0.0.1, port 8087).
3. Explicitly bind the client socket to any free local ephemeral port (port 0)
   so the receive thread can start listening before any packet is sent.
4. Launch the background receive task.
5. Run the sending loop on the main thread:
   - Prompt "You: " and read a full line from the user.
   - If the line is "exit", quit the loop.
   - Send the line as a UDP datagram to the server.
6. Close the socket and release network resources.

================================================================================
EXPLANATION
================================================================================
This client pairs with the UDP chat server on port 8087, allowing simultaneous
sending and receiving over connectionless UDP sockets.

1. Why the Client Must `bind()` with Port `0`:
   Normally a UDP client skips `bind()` because the OS automatically assigns a
   random local port on the first `sendto()`. However, here `_beginthread` starts
   `receiveLoop` *before* the user sends the first message. On Windows Winsock,
   calling `recvfrom()` on an unbound socket fails immediately with `WSAEINVAL`
   (`n <= 0`), which would kill the receive thread right at startup! Binding
   `local.sin_port = 0` tells Windows to pick a free ephemeral port right away so
   `receiveLoop` safely blocks in `recvfrom()`.

2. Sending & Receiving Concurrently:
   Once running, the user sends the first message (e.g., `"hi"`) via `sendto()`
   to `127.0.0.1:8087` (change to the server's IPv4 address for two-PC mode),
   allowing the server to learn the client's address. From that point on, both
   `receiveLoop` and the main `getline()` + `sendto()` loop operate independently
   until `"exit"` closes the socket.
================================================================================
*/
