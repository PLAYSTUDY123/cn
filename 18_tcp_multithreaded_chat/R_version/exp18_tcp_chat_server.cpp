// Experiment 18: TCP Multithreaded Chat (Server)
// Windows: g++ exp18_tcp_chat_server.cpp -lws2_32 -o server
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
            cout << "\nClient disconnected.\n";
            break;
        }
        buf[n] = '\0';
        cout << "\nClient: " << buf << "\nYou: " << flush;
    }
}

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    int srv = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8086);

    bind(srv, (sockaddr*)&addr, sizeof(addr));
    listen(srv, 1);
    cout << "TCP Chat Server waiting on port 8086...\n";

    int cli = accept(srv, NULL, NULL);
    cout << "Client connected! Type messages (type 'exit' to quit).\n";

    _beginthread(receiveLoop, 0, &cli);

    string msg;
    while (true) {
        cout << "You: ";
        getline(cin, msg);
        if (msg == "exit") break;
        send(cli, msg.c_str(), (int)msg.size(), 0);
    }

    closesocket(cli);
    closesocket(srv);
    WSACleanup();
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
Background Receive Task (socket):
    Loop forever:
        Wait for incoming data from the connected peer.
        If connection closed or error occurred, print disconnect notice and stop.
        Null-terminate the received text, display it on a fresh line, and
        re-print the "You: " prompt immediately.

Main Execution Flow:
1. Initialize the network socket subsystem, create a TCP socket, bind it to port
   8086, and start listening.
2. Accept the incoming client connection.
3. Launch the background receive task passing the connected client socket so
   receiving happens concurrently with keyboard input.
4. Run the sending loop on the main thread:
   - Prompt "You: " and read a full line typed by the user.
   - If the user types "exit", break out of the loop.
   - Otherwise send the message over the TCP connection.
5. Close the client and listening sockets and clean up network resources.

================================================================================
EXPLANATION
================================================================================
This server implements a full-duplex TCP chat application using two concurrent
threads—one dedicated to receiving messages and one dedicated to sending them.

1. Why Single-Threaded Chat Doesn't Work:
   Both `recv()` (waiting for network packets) and `getline()` (waiting for the
   user to press Enter) are *blocking* operations. In a single-threaded loop, if
   the server blocks on `getline()`, any messages sent by the client sit unseen
   until the server user types something—making real-time chat impossible.

2. Concurrency with `_beginthread`:
   After `accept()` returns the connected client socket `cli`, `_beginthread`
   (from `<process.h>`) spawns `receiveLoop` in a separate thread, passing `&cli`.
   Because TCP sockets support full-duplex communication, one thread can safely
   block on `recv()` while the main thread simultaneously blocks on `getline()`
   and calls `send()`.

3. Keeping the Console Prompt Clean:
   Inside `receiveLoop`, `buf[n] = '\0'` terminates the received bytes as a valid
   C-string, then it prints `"\nClient: " << buf << "\nYou: " << flush`. Printing
   `\n` before `"Client:"` avoids mashing incoming messages onto `"You: "`, and
   `flush` forces the prompt to appear immediately without waiting for a newline.
   Typing `"exit"` on the main thread exits the loop, closes `cli` and `srv`
   (triggering TCP `FIN`), and terminates the process.
================================================================================
*/
