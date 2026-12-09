// Experiment 18: TCP Multithreaded Chat (Client)
// Windows: g++ exp18_tcp_chat_client.cpp -lws2_32 -o client
#include <iostream>
#include <string>
#include <process.h>
#include <winsock2.h>
using namespace std;

void receiveLoop(void* arg) {
    int sock = *(int*)arg;
    char buf[1024];
    while (true) {
        int n = recv(sock, buf, sizeof(buf) - 1, 0);
        if (n <= 0) {
            cout << "\nServer disconnected.\n";
            break;
        }
        buf[n] = '\0';
        cout << "\nServer: " << buf << "\nYou: " << flush;
    }
}

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in srv{};
    srv.sin_family = AF_INET;
    srv.sin_addr.s_addr = inet_addr("127.0.0.1");
    srv.sin_port = htons(8086);

    if (connect(sock, (sockaddr*)&srv, sizeof(srv)) < 0) {
        cout << "Connection failed!\n";
        return 1;
    }
    cout << "Connected to TCP Chat Server! Type messages (type 'exit' to quit).\n";

    _beginthread(receiveLoop, 0, &sock);

    string msg;
    while (true) {
        cout << "You: ";
        getline(cin, msg);
        if (msg == "exit") break;
        send(sock, msg.c_str(), (int)msg.size(), 0);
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
        Wait for a message from the server.
        If disconnected or error, print disconnect message and exit loop.
        Null-terminate the text, print it with a fresh "You: " prompt, and flush.

Main Execution Flow:
1. Initialize the network socket subsystem, create a TCP socket, and connect to
   the chat server at port 8086 (exit if connection fails).
2. Spawn the background receive thread to listen continuously for server messages.
3. Run the sending loop on the main thread:
   - Prompt "You: " and read a line of input.
   - If the line is "exit", stop chatting.
   - Send the line to the server over the TCP stream.
4. Close the socket and release network resources.

================================================================================
EXPLANATION
================================================================================
This client connects to the TCP chat server on port 8086 and mirrors its
two-thread design so both users can send multiple messages anytime without taking
turns.

1. Connecting & Launching the Listener Thread:
   After `connect()` completes the TCP 3-way handshake with `127.0.0.1:8086`
   (replace `"127.0.0.1"` with the server's IPv4 address on a 2-PC setup),
   `_beginthread(receiveLoop, 0, &sock)` starts the background receiver thread
   sharing the connected socket `sock`.

2. Independent Sending & Receiving:
   - The background thread runs an endless `recv()` loop, displaying `"Server: ..."`
     the instant a packet arrives and flushing `"You: "` so the input prompt stays
     visible. If the server closes its side (`n <= 0`), it notifies the user.
   - Meanwhile, the main thread reads lines via `getline(cin, msg)` (preserving
     spaces in chat sentences) and sends them with `send()` until `"exit"` is
     entered, at which point `closesocket(sock)` tears down the TCP session.
================================================================================
*/
