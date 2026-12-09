// Experiment 10b: TCP File Transfer (Client - sends file)
// Windows: g++ exp10b_tcp_file_client.cpp -lws2_32 -o client
#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    string filename;
    cout << "Enter file name to send: ";
    cin >> filename;

    ifstream in(filename.c_str(), ios::binary);
    if (!in) {
        cout << "Cannot open file!\n";
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in srv{};
    srv.sin_family = AF_INET;
    srv.sin_addr.s_addr = inet_addr("127.0.0.1");
    srv.sin_port = htons(8081);

    if (connect(sock, (sockaddr*)&srv, sizeof(srv)) < 0) {
        cout << "Connection failed!\n";
        return 1;
    }

    char buf[4096];
    while (in.read(buf, sizeof(buf)) || in.gcount() > 0) {
        send(sock, buf, (int)in.gcount(), 0);
    }
    cout << "File sent successfully.\n";

    in.close();
    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Initialize the network socket subsystem and ask the user for the filename to
   transfer.
2. Open the source file in binary read mode; exit with an error if it does not
   exist.
3. Create a TCP socket and connect to the server at port 8081.
4. Read the file in 4 KB chunks until end-of-file:
   - For each full or partial trailing chunk read, send the exact number of bytes
     read over the TCP connection.
5. Close the file and socket (closing signals end-of-stream to the server) and
   clean up network resources.

================================================================================
EXPLANATION
================================================================================
This client streams a local file over TCP port 8081 to the file server in fixed
4 KB blocks.

1. File Validation Before Connecting:
   The client first reads `filename` and opens `ifstream in(..., ios::binary)`.
   Checking `if (!in)` right away avoids opening an empty connection to the
   server if the user mistypes the filename.

2. Handling the Final Partial Chunk (`in.gcount() > 0`):
   In C++, `in.read(buf, sizeof(buf))` evaluates to `false` on the last chunk if
   fewer than 4096 bytes remain before EOF—even though those remaining bytes
   were still placed into `buf`. Combining the check with `|| in.gcount() > 0`
   guarantees that the trailing partial block is transmitted with its exact byte
   count `(int)in.gcount()`.

3. Implicit End-of-File via `closesocket`:
   Once the file finishes, `closesocket(sock)` sends a TCP `FIN` segment to the
   server, causing the server's `recv()` loop to return `0` and finalize
   `received_file.txt`.
================================================================================
*/
