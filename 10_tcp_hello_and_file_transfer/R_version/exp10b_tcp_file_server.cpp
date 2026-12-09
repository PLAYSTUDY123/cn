// Experiment 10b: TCP File Transfer (Server - receives file)
// Windows: g++ exp10b_tcp_file_server.cpp -lws2_32 -o server
#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    int srv = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8081);

    bind(srv, (sockaddr*)&addr, sizeof(addr));
    listen(srv, 1);
    cout << "TCP File Server listening on port 8081...\n";

    int cli = accept(srv, NULL, NULL);
    ofstream out("received_file.txt", ios::binary);
    char buf[4096];
    int n;
    while ((n = recv(cli, buf, sizeof(buf), 0)) > 0) {
        out.write(buf, n);
    }
    cout << "File received and saved as received_file.txt\n";

    out.close();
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
   8081, and listen for a client.
2. Accept the incoming client connection.
3. Open a destination file ("received_file.txt") in binary write mode.
4. Repeatedly read chunks (up to 4 KB at a time) from the TCP connection:
   - While bytes received > 0, write that exact byte count to the output file.
   - Stop when read returns 0 (indicating the client finished and closed the
     connection) or an error occurs.
5. Close the output file, close both sockets, and clean up socket resources.

================================================================================
EXPLANATION
================================================================================
This server receives any text (or general byte) stream sent over TCP port 8081
and saves it verbatim into `received_file.txt`.

1. TCP Setup & Binary File Output:
   After initializing Winsock, binding port `8081`, and accepting a connection on
   `cli`, the server opens `ofstream out("received_file.txt", ios::binary)`. Using
   `ios::binary` ensures Windows writes exact bytes without converting `\n` into
   `\r\n`, keeping the received file identical to the original.

2. Chunked Stream Reading & EOF Detection:
   TCP is an ordered byte stream rather than message-framed packets, so a single
   `send()` on the client might arrive split across multiple `recv()` calls (or
   merged together). The `while ((n = recv(cli, buf, sizeof(buf), 0)) > 0)` loop
   reads up to 4096 bytes per call and passes `n`—the actual number of bytes
   received, never `sizeof(buf)`—to `out.write(buf, n)`. When the client closes
   its socket, TCP delivers a `FIN`, `recv()` returns `0`, and the loop ends
   cleanly before closing the file and sockets.
================================================================================
*/
