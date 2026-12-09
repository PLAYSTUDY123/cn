// Experiment 11a: TCP Arithmetic Calculator (Server)
// Windows: g++ exp11a_tcp_calc_arith_server.cpp -lws2_32 -o server
#include <iostream>
#include <sstream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    int srv = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8082);

    bind(srv, (sockaddr*)&addr, sizeof(addr));
    listen(srv, 1);
    cout << "Arithmetic Calculator Server listening on port 8082...\n";

    int cli = accept(srv, NULL, NULL);
    char buf[256] = {0};
    int n = recv(cli, buf, sizeof(buf) - 1, 0);
    if (n > 0) {
        double a, b, res = 0;
        char op;
        stringstream ss(buf);
        ss >> a >> op >> b;

        string reply;
        if (op == '+') res = a + b;
        else if (op == '-') res = a - b;
        else if (op == '*') res = a * b;
        else if (op == '/') {
            if (b == 0) reply = "Error: Division by zero";
            else res = a / b;
        } else {
            reply = "Error: Unknown operator";
        }

        if (reply.empty()) {
            ostringstream out;
            out << res;
            reply = out.str();
        }
        send(cli, reply.c_str(), (int)reply.size(), 0);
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
1. Initialize the network socket subsystem, create a TCP socket, bind it to port
   8082, and wait for a client connection.
2. Accept the client and read the incoming arithmetic expression string.
3. Parse the first number, the operator symbol (+, -, *, /), and the second
   number from the received text.
4. Evaluate the operation:
   - For +, -, or *: compute the corresponding arithmetic result.
   - For /: check if the divisor is 0; if so, set an error message, otherwise
     compute the quotient.
   - For any other symbol: set an unknown-operator error message.
5. If no error occurred, format the numerical result as text.
6. Send the reply string back to the client, close both sockets, and release
   network resources.

================================================================================
EXPLANATION
================================================================================
This server implements a remote arithmetic calculator over TCP port 8082 using
a simple request-response text protocol.

1. TCP Server Setup:
   After `WSAStartup`, the server creates a `SOCK_STREAM` socket, binds it to
   `INADDR_ANY:8082`, calls `listen(srv, 1)`, and waits in `accept()` until the
   client connects.

2. Parsing the Expression (`stringstream`):
   `recv()` reads the client's string (such as `"10 + 5"` or `"10+5"`) into `buf`.
   Wrapping `buf` in `stringstream ss(buf)` and extracting `ss >> a >> op >> b`
   automatically skips whitespace and reads two `double` numbers with a single
   `char` operator in between.

3. Evaluation, Error Handling & Reply:
   The `if / else if` chain computes `+`, `-`, `*`, or `/`. Division checks
   `if (b == 0)` first so the server returns `"Error: Division by zero"` cleanly
   instead of producing `inf` or `nan`. Any unrecognized operator sets
   `"Error: Unknown operator"`. If `reply` is still empty (meaning a valid
   calculation succeeded), `ostringstream` converts `res` to a compact string,
   `send()` transmits it back to `cli`, and both sockets are closed.
================================================================================
*/
