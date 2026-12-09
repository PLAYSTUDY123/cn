// Experiment 11b: TCP Trigonometry Calculator (Client)
// Windows: g++ exp11b_tcp_calc_trig_client.cpp -lws2_32 -o client
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in srv{};
    srv.sin_family = AF_INET;
    srv.sin_addr.s_addr = inet_addr("127.0.0.1");
    srv.sin_port = htons(8083);

    if (connect(sock, (sockaddr*)&srv, sizeof(srv)) < 0) {
        cout << "Connection failed!\n";
        return 1;
    }

    string expr;
    cout << "Enter function and angle in degrees (e.g., sin 30): ";
    getline(cin, expr);
    send(sock, expr.c_str(), (int)expr.size(), 0);

    char buf[256] = {0};
    int n = recv(sock, buf, sizeof(buf) - 1, 0);
    if (n > 0) cout << "Result = " << buf << "\n";

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Initialize the network socket subsystem, create a TCP socket, and connect to
   the trigonometry server at port 8083.
2. Read the function name and angle in degrees as one line (e.g., "sin 30").
3. Send the request line to the server over TCP.
4. Wait for the server's reply, display the computed result, and close the socket.

================================================================================
EXPLANATION
================================================================================
This client connects to the Trigonometry Calculator server on port 8083, sends
the user's query, and prints the server's answer.

1. Connection & Full-Line Input:
   Like the arithmetic client, it uses `connect()` to establish a TCP stream to
   `127.0.0.1:8083` (update the IP for two-PC peer-to-peer mode) and reads the
   request with `getline(cin, expr)` so both the function name and angle
   (`"sin 30"`, `"cos 60"`, `"tan 45"`) are captured together past the space.

2. Request/Response Exchange:
   `send()` transmits `expr`, `recv()` waits for the formatted numerical string
   from the server, prints `"Result = <value>"`, and `closesocket()` initiates
   the TCP FIN teardown.
================================================================================
*/
