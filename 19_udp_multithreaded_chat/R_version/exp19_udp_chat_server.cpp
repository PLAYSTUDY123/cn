// Experiment 19: UDP Multithreaded Chat (Server)
// Windows: g++ exp19_udp_chat_server.cpp -lws2_32 -o server
#include <iostream>
#include <string>
#include <process.h>
#include <winsock2.h>
using namespace std;

sockaddr_in cliAddr{};
bool hasClient = false;

void receiveLoop(void* arg) {
    int sock = *(int*)arg;
    char buf[1024];
    int len = sizeof(cliAddr);
    while (true) {
        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&cliAddr, &len);
        if (n <= 0) break;
        hasClient = true;
        buf[n] = '\0';
        cout << "\nClient: " << buf << "\nYou: " << flush;
    }
}

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8087);

    bind(sock, (sockaddr*)&addr, sizeof(addr));
    cout << "UDP Chat Server listening on port 8087 (wait for client's first message)...\n";

    _beginthread(receiveLoop, 0, &sock);

    string msg;
    while (true) {
        cout << "You: ";
        getline(cin, msg);
        if (msg == "exit") break;
        if (hasClient)
            sendto(sock, msg.c_str(), (int)msg.size(), 0, (sockaddr*)&cliAddr, sizeof(cliAddr));
        else
            cout << "(Waiting for client to send a message first)\n";
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
Shared State: saved client address, client-known flag (initially false)

Background Receive Task (socket):
    Loop forever:
        Receive a UDP datagram and capture the sender's address.
        If socket error, exit loop.
        Mark client-known flag = true (we now know where to send replies).
        Null-terminate the message, print it, and flush the "You: " prompt.

Main Execution Flow:
1. Initialize the network socket subsystem, create a UDP socket, and bind it to
   port 8087.
2. Start the background receive task immediately (no accept step exists in UDP).
3. Run the sending loop on the main thread:
   - Prompt "You: " and read a line from the keyboard.
   - If the line is "exit", break out of the loop.
   - If the client-known flag is true, send the message as a UDP datagram to the
     saved client address; otherwise remind the user to wait for the client's
     first message.
4. Close the socket and release network resources.

================================================================================
EXPLANATION
================================================================================
This server runs a two-thread full-duplex chat over connectionless UDP datagrams
on port 8087.

1. Why `hasClient` & `cliAddr` Are Required:
   In TCP (Exp 18), `accept()` returns a connected socket already bound to the
   client's IP and port. UDP has no `accept()`—before the client transmits at
   least one datagram, the server has no idea what IP address or ephemeral port
   the client is using. Therefore, `cliAddr` and `hasClient` are declared globally
   so both threads can share them.

2. Learning the Peer Address in `receiveLoop`:
   As soon as the client sends its first message, `recvfrom(sock, ..., &cliAddr,
   &len)` populates `cliAddr` with the client's exact IP and port and sets
   `hasClient = true`, then prints the message and flushes `"You: "`.

3. Concurrent Sending on the Main Thread:
   While `receiveLoop` stays blocked in `recvfrom()`, the main thread reads lines
   with `getline()`. If `hasClient` is still `false`, it warns `(Waiting for
   client to send a message first)` instead of calling `sendto()` on an empty
   address. Once `hasClient` is `true`, every typed line is sent via `sendto()`
   directly to `cliAddr` until `"exit"` closes the socket.
================================================================================
*/
