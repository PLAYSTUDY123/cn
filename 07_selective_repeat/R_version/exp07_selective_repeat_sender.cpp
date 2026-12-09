// Experiment 7: Selective Repeat Sliding Window Protocol - Sender (Peer 1)
// Windows: g++ exp07_selective_repeat_sender.cpp -lws2_32 -o tx7
// Wireshark filter: udp.port == 9007
#include <iostream>
#include <vector>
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
    srv.sin_port = htons(9007);

    vector<bool> acked(totalFrames + 1, false);
    int base = 1;
    char buf[128];
    int len = sizeof(srv);

    while (base <= totalFrames) {
        int end = min(base + winSize - 1, totalFrames);
        cout << "\nWindow [" << base << " .. " << end << "]\n";

        int sentCount = 0;
        for (int f = base; f <= end; f++) {
            if (acked[f]) continue;
            string pkt = "FRAME " + to_string(f);
            cout << "  Sending " << pkt << "\n";
            sendto(sock, pkt.c_str(), (int)pkt.size(), 0, (sockaddr*)&srv, sizeof(srv));
            sentCount++;
        }

        for (int i = 0; i < sentCount; i++) {
            int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&srv, &len);
            if (n <= 0) break;
            buf[n] = '\0';
            int f = 0;
            if (sscanf(buf, "ACK %d", &f) == 1 && f >= 1 && f <= totalFrames) {
                acked[f] = true;
                cout << "  Received " << buf << "\n";
            } else {
                cout << "  Received " << buf << " (will retransmit)\n";
            }
        }

        while (base <= totalFrames && acked[base]) base++;
    }

    sendto(sock, "DONE", 4, 0, (sockaddr*)&srv, sizeof(srv));
    cout << "All frames sent using Selective Repeat!\n";

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Initialize the network socket subsystem and read total frames and window size.
2. Create a UDP socket with an 800 ms receive timeout targeting port 9007.
3. Maintain a per-frame acknowledgment flag table (all initially false) and set
   window base = 1.
4. Repeat while base <= total frames:
   - Compute window end = min(base + window size - 1, total frames).
   - Loop through frames in [base .. end]:
     - Skip any frame already marked as acknowledged.
     - Send each unacknowledged frame and count how many were transmitted.
   - Wait for up to that many responses from the receiver:
     - If an "ACK <f>" arrives, mark frame f as acknowledged.
     - If a "NACK <f>" or timeout occurs, leave frame f unacknowledged so only
       missing frames resend on the next pass.
   - Advance base forward past every consecutively acknowledged frame starting at
     base.
5. Send "DONE" to close the session and release the socket.

================================================================================
EXPLANATION
================================================================================
This sender implements Selective Repeat ARQ, tracking individual frame status so
only lost or corrupted frames ever need retransmission.

1. Per-Frame State (`vector<bool> acked`):
   Unlike Go-Back-N (which only remembers a single cumulative `base`), Selective
   Repeat allocates `acked[1..totalFrames]` initialized to `false`. That allows
   later frames in a window to be marked delivered even when an earlier frame fails.

2. Selective Sending & Reply Processing:
   Inside `while (base <= totalFrames)`, the first loop scans `[base .. end]` and
   skips any frame where `acked[f]` is already `true` (`if (acked[f]) continue`).
   `sentCount` records how many frames were actually transmitted in this round.
   The second loop calls `recvfrom()` `sentCount` times: `"ACK %d"` sets
   `acked[f] = true`, whereas `"NACK %d"` leaves `acked[f]` as `false`.

3. Sliding the Window:
   After collecting replies, `while (base <= totalFrames && acked[base]) base++`
   slides `base` forward past all contiguous acknowledged frames from the left edge.
   For example, if window `[1..4]` gets `ACK 1`, `NACK 2`, `ACK 3`, `ACK 4`, then
   `base` moves from `1` to `2` (stopping at `2`). On the next iteration, window
   `[2..5]` skips `3` and `4` and transmits ONLY Frame `2` and new Frame `5`.
================================================================================
*/
