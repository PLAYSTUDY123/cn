// Experiment 11a: TCP Arithmetic Calculator (Client)
// Windows: g++ exp11a_tcp_calc_arith_client.cpp -lws2_32 -o client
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
    srv.sin_port = htons(8082);

    if (connect(sock, (sockaddr*)&srv, sizeof(srv)) < 0) {
        cout << "Connection failed!\n";
        return 1;
    }

    string expr;
    cout << "Enter expression (e.g., 10 + 5): ";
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
   the arithmetic calculator server at port 8082.
2. Prompt the user to type a full arithmetic expression line (e.g., "10 + 5").
3. Send the expression text to the server over the TCP connection.
4. Wait for the server's calculated answer (or error string) and print it.
5. Close the socket and clean up network resources.

================================================================================
EXPLANATION
================================================================================
This client acts as the user interface for the remote TCP arithmetic calculator
running on port 8082.

1. Connecting to the Server:
   After initializing Winsock and creating a `SOCK_STREAM` socket, the client
   targets `127.0.0.1:8082` (change `"127.0.0.1"` to the server PC's IPv4 address
   for two-machine testing) and calls `connect()`. If the server is not yet
   listening, `connect()` fails and the program exits with code `1`.

2. Reading Full-Line Input (`getline`):
   Arithmetic expressions like `"10 + 5"` contain spaces, so `getline(cin, expr)`
   is used instead of `cin >> expr` (which would stop at the first space).
   `send()` transmits the entire string in one call, `recv()` blocks until the
   server replies into zero-initialized `buf`, and the program prints `"Result = "`
   before closing the socket.
================================================================================
*/
