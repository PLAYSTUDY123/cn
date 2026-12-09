// Experiment 13: UDP File Transfer with 1-Bit Sequence Numbers & ACK (Server)
// Windows: g++ exp13_udp_file_server.cpp -lws2_32 -o server
#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    string outName;
    cout << "Enter output filename (e.g., recv.txt / recv.py / recv.mp3 / recv.mp4): ";
    cin >> outName;

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in addr{}, cli{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8085);

    bind(sock, (sockaddr*)&addr, sizeof(addr));
    cout << "UDP File Server listening on port 8085...\n";

    ofstream out(outName.c_str(), ios::binary);
    char buf[1025];
    int len = sizeof(cli), expected = 0;
    long long total = 0;

    while (true) {
        int n = recvfrom(sock, buf, sizeof(buf), 0, (sockaddr*)&cli, &len);
        if (n <= 0) break;
        if (n == 3 && memcmp(buf, "EOF", 3) == 0) break;

        int seq = buf[0] - '0';
        if (seq == expected) {
            out.write(buf + 1, n - 1);
            total += (n - 1);
            expected = 1 - expected;
        }
        char ack = '0' + seq;
        sendto(sock, &ack, 1, 0, (sockaddr*)&cli, len);
    }

    cout << "Received " << total << " bytes -> saved to " << outName << "\n";
    out.close();
    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Initialize the network socket subsystem and prompt for the output filename
   (works for script, text, audio, or video files).
2. Create a UDP socket, bind it to port 8085, and open the destination file in
   binary write mode.
3. Set expected sequence bit = 0 and total byte count = 0.
4. Loop until end-of-file:
   - Receive a datagram from the client.
   - If the datagram equals the 3-byte "EOF" marker (or a socket error occurs),
     exit the loop.
   - Read the 1-bit sequence tag from the first byte of the packet.
   - If the tag matches the expected sequence bit:
     - Write the remaining payload bytes (skipping the 1-byte header) to disk,
       add payload size to total bytes, and flip expected sequence (0 <-> 1).
   - Send a 1-byte acknowledgment containing the received sequence bit back to
     the client (even for duplicate packets so the client can advance).
5. Print total bytes received, close the file and socket, and clean up.

================================================================================
EXPLANATION
================================================================================
Because UDP provides raw, connectionless datagrams with no built-in reliability
or end-of-stream signal, this server layers a lightweight Stop-and-Wait ARQ
protocol on top of UDP port 8085 so scripts, text, audio, and video files all
arrive without corruption or duplication.

1. Packet Structure & Binary Writing:
   Each incoming data packet uses `buf[1025]`: byte `buf[0]` holds `'0'` or `'1'`
   (the 1-bit sequence number), and `buf[1 .. n-1]` holds up to 1024 bytes of
   raw file data. Opening `ofstream out` with `ios::binary` keeps every file type
   (`.py`, `.txt`, `.mp3`, `.mp4`) byte-exact.

2. Detecting End-of-File Safely:
   In TCP, closing the socket causes `recv()` to return `0`. In UDP, there is no
   connection to close, so the client sends a 3-byte control packet `"EOF"`.
   Checking `if (n == 3 && memcmp(buf, "EOF", 3) == 0)` stops the loop cleanly.
   Notice `"EOF"` can never collide with a real data packet because every data
   packet starts with `'0'` or `'1'`, never `'E'`.

3. Duplicate Protection & Acknowledgment:
   If the server's 1-byte ACK was lost in transit, the client will time out and
   retransmit the same chunk with the same `seq`. Because `expected` already
   flipped when that chunk arrived the first time, `seq == expected` evaluates
   to `false`, so `out.write()` is skipped (preventing duplicate bytes in the
   file), while `sendto(sock, &ack, 1, ...)` still re-sends the ACK so the
   client does not get stuck retransmitting forever.
================================================================================
*/
