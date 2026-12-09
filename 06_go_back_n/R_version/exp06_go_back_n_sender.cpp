// Experiment 6: Go-Back-N Sliding Window Protocol - Sender (Peer 1)
// Windows: g++ exp06_go_back_n_sender.cpp -lws2_32 -o tx6
// Wireshark filter: udp.port == 9006
#include <iostream>
#include <string>
#include <cstdio>
#include <algorithm>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    int totalFrames, winSize;
    cout << "Enter total frames: "; cin >> totalFrames;
    cout << "Enter window size: ";  cin >> winSize;

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    DWORD timeout = 800;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));

    sockaddr_in srv{};
    srv.sin_family = AF_INET;
    srv.sin_addr.s_addr = inet_addr("127.0.0.1");
    srv.sin_port = htons(9006);

    int base = 1;
    char buf[128];
    int len = sizeof(srv);

    while (base <= totalFrames) {
        int end = min(base + winSize - 1, totalFrames);
        cout << "\nSending window [" << base << " .. " << end << "]\n";
        for (int f = base; f <= end; f++) {
            string pkt = "FRAME " + to_string(f);
            sendto(sock, pkt.c_str(), (int)pkt.size(), 0, (sockaddr*)&srv, sizeof(srv));
        }

        int ackUpTo = base - 1;
        for (int i = base; i <= end; i++) {
            int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&srv, &len);
            if (n <= 0) break;
            buf[n] = '\0';
            int a = 0;
            sscanf(buf, "ACK %d", &a);
            if (a > ackUpTo) ackUpTo = a;
            cout << "  Received " << buf << "\n";
        }

        if (ackUpTo < end)
            cout << "Timeout/Loss! Going back to Frame " << (ackUpTo + 1) << "\n";
        base = ackUpTo + 1;
    }

    sendto(sock, "DONE", 4, 0, (sockaddr*)&srv, sizeof(srv));
    cout << "All frames sent using Go-Back-N!\n";

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Initialize the network socket subsystem and read total frames and window size.
2. Create a UDP socket with an 800 ms receive timeout and target port 9006.
3. Set window start (base) = 1.
4. While base <= total frames:
   - Compute window end = min(base + window size - 1, total frames).
   - Transmit every frame from base through end back-to-back without pausing.
   - Track the highest cumulative ACK received (initialized to base - 1).
   - Attempt to collect up to (end - base + 1) ACKs from the receiver:
     - If a receive times out (meaning a frame was dropped), stop waiting early.
     - Otherwise parse the ACK number and update the highest ACK seen.
   - If the highest ACK is less than window end, report a loss and "go back" to
     retransmit starting from (highest ACK + 1); otherwise slide the window past
     the entire acknowledged range.
   - Update base = highest ACK + 1.
5. Send "DONE" to finish and close the socket.

================================================================================
EXPLANATION
================================================================================
This sender demonstrates Go-Back-N pipelined ARQ, sending multiple frames per
window and sliding forward using cumulative acknowledgments.

1. Window Setup & Timer:
   `base` marks the oldest unacknowledged frame (starting at `1`). `end` is
   clamped with `min(base + winSize - 1, totalFrames)` so the final window does
   not overshoot `totalFrames`. An 800 ms `SO_RCVTIMEO` prevents `recvfrom()`
   from hanging when a frame is dropped.

2. Bursting the Window:
   Unlike Stop-and-Wait, the first `for` loop immediately sends all frames
   `base .. end` back-to-back (`"FRAME 1"`, `"FRAME 2"`, ...).

3. Cumulative ACKs & "Go-Back-N" Recovery:
   Suppose window `[1 .. 4]` is sent and Frame `2` is dropped.
   - The receiver accepts Frame `1` -> sends `ACK 1`.
   - Frame `2` is lost -> no ACK.
   - Frames `3` and `4` arrive out of order -> the receiver discards them and
     re-sends cumulative `ACK 1`.
   - The sender's second `for` loop reads 3 `ACK 1` packets, then times out on
     the 4th `recvfrom()` and breaks. Because `ackUpTo` is `1` (`< 4`), the sender
     prints `"Going back to Frame 2"` and sets `base = ackUpTo + 1 = 2`. On the
     next iteration, window `[2 .. 5]` is sent—retransmitting 2, 3, and 4 even
     though 3 and 4 had previously arrived!
================================================================================
*/
