// Experiment 11b: TCP Trigonometry Calculator (Server)
// Windows: g++ exp11b_tcp_calc_trig_server.cpp -lws2_32 -o server
#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    int srv = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8083);

    bind(srv, (sockaddr*)&addr, sizeof(addr));
    listen(srv, 1);
    cout << "Trigonometry Calculator Server listening on port 8083...\n";

    int cli = accept(srv, NULL, NULL);
    char buf[256] = {0};
    int n = recv(cli, buf, sizeof(buf) - 1, 0);
    if (n > 0) {
        string func;
        double deg, res = 0;
        stringstream ss(buf);
        ss >> func >> deg;

        const double PI = 3.14159265358979323846;
        double rad = deg * PI / 180.0;
        string reply;

        if (func == "sin") res = sin(rad);
        else if (func == "cos") res = cos(rad);
        else if (func == "tan") res = tan(rad);
        else reply = "Error: Use sin, cos, or tan";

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
   8083, and listen for an incoming client.
2. Accept the connection and receive the trigonometric request text.
3. Extract the function name (sin, cos, or tan) and the angle in degrees.
4. Convert the angle from degrees to radians (angle * pi / 180).
5. Compute sin, cos, or tan of the radian angle, or prepare an error message if
   the function name is unrecognized.
6. Format the result as text, send it back to the client, and close all sockets.

================================================================================
EXPLANATION
================================================================================
This server evaluates trigonometric functions (`sin`, `cos`, `tan`) sent by a
remote TCP client on port 8083.

1. Port Isolation & Setup:
   It binds TCP port `8083` (separate from the arithmetic server on `8082`) and
   waits in `accept()` for a client request.

2. Parsing & Degree-to-Radian Conversion:
   `stringstream ss(buf)` extracts the function string `func` and angle `deg`
   (for example, `"sin 30"`). Because C++ `<cmath>` functions `sin()`, `cos()`,
   and `tan()` require angles in **radians** rather than degrees, the server
   multiplies `deg` by `PI / 180.0` before calling the math library (`sin(30 deg)`
   becomes `sin(0.523599 rad) = 0.5`).

3. Formatting & Response:
   Unsupported function names produce `"Error: Use sin, cos, or tan"`. Otherwise
   `ostringstream` converts `res` to text and `send()` returns the result over
   `cli` before closing both sockets and cleaning up Winsock.
================================================================================
*/
