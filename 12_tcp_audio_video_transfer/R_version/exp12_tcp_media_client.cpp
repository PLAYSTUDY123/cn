// Experiment 12: TCP Audio / Video File Transfer (Client - sends media file)
// Windows: g++ exp12_tcp_media_client.cpp -lws2_32 -o client
#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    string inName;
    cout << "Enter audio/video file to send (e.g., song.mp3 or clip.mp4): ";
    cin >> inName;

    ifstream in(inName.c_str(), ios::binary);
    if (!in) {
        cout << "Cannot open file!\n";
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in srv{};
    srv.sin_family = AF_INET;
    srv.sin_addr.s_addr = inet_addr("127.0.0.1");
    srv.sin_port = htons(8084);

    if (connect(sock, (sockaddr*)&srv, sizeof(srv)) < 0) {
        cout << "Connection failed!\n";
        return 1;
    }

    char buf[4096];
    long long total = 0;
    while (in.read(buf, sizeof(buf)) || in.gcount() > 0) {
        int bytes = (int)in.gcount();
        send(sock, buf, bytes, 0);
        total += bytes;
    }
    cout << "Sent " << total << " bytes.\n";

    in.close();
    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Initialize the network socket subsystem and prompt for the input audio/video
   filename.
2. Open the file in binary read mode; stop with an error if opening fails.
3. Create a TCP socket and connect to the media server at port 8084.
4. Initialize a total byte counter and read the file in 4 KB chunks until EOF:
   - Send the exact number of bytes read in each chunk (including any smaller
     final chunk) and add to the total byte counter.
5. Print the total bytes sent, close the file and socket (signaling EOF to the
   server), and clean up network resources.

================================================================================
EXPLANATION
================================================================================
This client reads any audio or video file in binary mode and streams it reliably
over TCP port 8084.

1. Binary Input & Early Check:
   The client reads `inName` and opens `ifstream in(inName.c_str(), ios::binary)`.
   Checking `if (!in)` prevents opening a TCP session if the file doesn't exist.
   In binary mode, bytes like `0x1A` (Ctrl+Z, treated as EOF in old DOS text mode)
   are read normally as raw media data.

2. Streaming Loop & Byte Accounting:
   `while (in.read(buf, sizeof(buf)) || in.gcount() > 0)` ensures both full
   4096-byte reads and the shorter final read at EOF are processed. `in.gcount()`
   gives the exact byte count read into `buf`, which is passed to `send()` and
   summed into `long long total`. Comparing the client's `"Sent X bytes"` with the
   server's `"Received X bytes"` gives instant verification that the entire media
   file arrived intact.
================================================================================
*/
