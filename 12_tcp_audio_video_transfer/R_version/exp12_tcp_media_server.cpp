// Experiment 12: TCP Audio / Video File Transfer (Server - receives media file)
// Windows: g++ exp12_tcp_media_server.cpp -lws2_32 -o server
#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    string outName;
    cout << "Enter output filename (e.g., recv_audio.mp3 or recv_video.mp4): ";
    cin >> outName;

    int srv = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8084);

    bind(srv, (sockaddr*)&addr, sizeof(addr));
    listen(srv, 1);
    cout << "TCP Media Server listening on port 8084...\n";

    int cli = accept(srv, NULL, NULL);
    ofstream out(outName.c_str(), ios::binary);
    char buf[4096];
    int n;
    long long total = 0;
    while ((n = recv(cli, buf, sizeof(buf), 0)) > 0) {
        out.write(buf, n);
        total += n;
    }
    cout << "Received " << total << " bytes -> saved to " << outName << "\n";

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
1. Initialize the network socket subsystem and ask the user for the output media
   filename (e.g., recv_audio.mp3 or recv_video.mp4).
2. Create a TCP socket, bind it to port 8084, listen for a connection, and accept
   the incoming client.
3. Open the destination file in binary write mode so raw media bytes are not
   modified.
4. Maintain a 64-bit total byte counter and read 4 KB chunks in a loop:
   - While incoming bytes > 0, write those exact bytes to the output file and
     accumulate the total byte count.
   - Exit when the client closes the connection (0 bytes read).
5. Print the total bytes received, close the file and sockets, and clean up.

================================================================================
EXPLANATION
================================================================================
This server receives binary audio or video files over TCP port 8084 and writes
them intact to disk.

1. Why `ios::binary` Is Mandatory for Media Files:
   Text files only use printable characters and newlines, whereas `.mp3`, `.wav`,
   and `.mp4` files contain arbitrary bytes from `0x00` to `0xFF`. Without
   `ios::binary`, Windows text-mode streams can corrupt `0x0A` (`\n`) bytes by
   inserting `0x0D` (`\r`), ruining the media container. Binary mode writes every
   byte verbatim.

2. Constant-Memory Chunk Streaming:
   Instead of allocating gigabytes of RAM for a large video, the server reuses a
   4096-byte buffer `buf`. Each `recv()` returns `n` (between 1 and 4096), writes
   `out.write(buf, n)`, and adds `n` to `long long total` (64-bit so large files
   cannot overflow). When the client finishes sending and calls `closesocket()`,
   TCP sends `FIN`, `recv()` returns `0`, and the saved file is immediately
   playable.
================================================================================
*/
