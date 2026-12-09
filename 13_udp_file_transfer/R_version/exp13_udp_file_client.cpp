// Experiment 13: UDP File Transfer with 1-Bit Sequence Numbers & ACK (Client)
// Windows: g++ exp13_udp_file_client.cpp -lws2_32 -o client
#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    string inName;
    cout << "Enter file to send (script/text/audio/video): ";
    cin >> inName;

    ifstream in(inName.c_str(), ios::binary);
    if (!in) {
        cout << "Cannot open file!\n";
        return 1;
    }

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    DWORD timeout = 1000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));

    sockaddr_in srv{};
    srv.sin_family = AF_INET;
    srv.sin_addr.s_addr = inet_addr("127.0.0.1");
    srv.sin_port = htons(8085);

    char buf[1025], ack = 0;
    int seq = 0;
    long long total = 0;

    while (in.read(buf + 1, 1024) || in.gcount() > 0) {
        int bytes = (int)in.gcount();
        buf[0] = '0' + seq;
        while (true) {
            sendto(sock, buf, bytes + 1, 0, (sockaddr*)&srv, sizeof(srv));
            int n = recvfrom(sock, &ack, 1, 0, NULL, NULL);
            if (n == 1 && ack == '0' + seq) break;
        }
        total += bytes;
        seq = 1 - seq;
    }
    sendto(sock, "EOF", 3, 0, (sockaddr*)&srv, sizeof(srv));
    cout << "Sent " << total << " bytes via UDP.\n";

    in.close();
    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Initialize the network socket subsystem, prompt for the input file (script,
   text, audio, or video), and open it in binary read mode.
2. Create a UDP socket, apply a 1-second receive timeout, and set the server
   destination to port 8085.
3. Initialize sequence bit = 0 and total bytes sent = 0.
4. Read the file in 1024-byte chunks until EOF:
   - Place the current sequence bit ('0' or '1') in front of the chunk.
   - Repeat until acknowledged:
     - Send the (header + chunk) datagram to the server.
     - Wait up to 1 second for a 1-byte ACK matching the current sequence bit.
     - If received, exit the retry loop; otherwise retransmit on timeout.
   - Add chunk size to total bytes and flip sequence bit (0 <-> 1).
5. Send the 3-byte "EOF" marker to inform the server the file is complete.
6. Print total bytes sent, close the file and socket, and clean up.

================================================================================
EXPLANATION
================================================================================
This client transfers any script, text, audio, or video file reliably over UDP
port 8085 by framing 1 KB chunks with a 1-bit Stop-and-Wait sequence tag.

1. Timeout & MTU-Friendly Chunking:
   `setsockopt(..., SO_RCVTIMEO, ...)` sets a 1000 ms timeout on `recvfrom()` so
   lost packets automatically trigger retransmission instead of hanging. Data is
   read into `buf + 1` in 1024-byte blocks (leaving `buf[0]` for `'0'` or `'1'`).
   Keeping datagrams at 1025 bytes ensures each packet fits well inside the
   standard 1500-byte Ethernet MTU without IP-layer fragmentation.

2. Zero-Copy Framing & Reliable Loop:
   Because `in.read(buf + 1, 1024)` writes directly after the 1-byte header slot,
   the client simply sets `buf[0] = '0' + seq` and sends `bytes + 1` bytes—no
   extra buffer copy needed. The inner `while (true)` loop transmits the packet
   and checks `if (n == 1 && ack == '0' + seq) break;`. Only when the matching
   ACK arrives does the client add `bytes` to `total`, toggle `seq = 1 - seq`,
   and read the next chunk.

3. Completion Signal:
   After the final chunk (including any smaller trailing read caught by
   `in.gcount() > 0`) is acknowledged, sending `"EOF"` tells the server to
   close its output file.
================================================================================
*/
