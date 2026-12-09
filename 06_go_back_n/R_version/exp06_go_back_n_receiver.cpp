// Experiment 6: Go-Back-N Sliding Window Protocol - Receiver (Peer 2)
// Windows: g++ exp06_go_back_n_receiver.cpp -lws2_32 -o rx6
// Wireshark filter: udp.port == 9006
#include <iostream>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    srand((unsigned)time(NULL));
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in addr{}, cli{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(9006);

    bind(sock, (sockaddr*)&addr, sizeof(addr));
    cout << "Go-Back-N Receiver listening on UDP port 9006...\n";

    int expected = 1;
    char buf[128];
    int len = sizeof(cli);

    while (true) {
        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&cli, &len);
        if (n <= 0) break;
        buf[n] = '\0';
        if (string(buf) == "DONE") { cout << "Transmission complete.\n"; break; }

        int f = 0;
        sscanf(buf, "FRAME %d", &f);

        if (rand() % 5 == 0) { // Simulate 20% packet loss
            cout << "Simulated drop of Frame " << f << "\n";
            continue;
        }

        if (f == expected) {
            cout << "Accepted Frame " << f << " -> sending ACK " << f << "\n";
            string ack = "ACK " + to_string(f);
            sendto(sock, ack.c_str(), (int)ack.size(), 0, (sockaddr*)&cli, len);
            expected++;
        } else {
            cout << "Out-of-order Frame " << f << " (expected " << expected << ") -> discarded, ACK " << (expected - 1) << "\n";
            string ack = "ACK " + to_string(expected - 1);
            sendto(sock, ack.c_str(), (int)ack.size(), 0, (sockaddr*)&cli, len);
        }
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Initialize the network socket subsystem, seed the random generator, create a
   UDP socket, and bind it to port 9006.
2. Track the next in-order frame number needed (expected = 1).
3. Loop until "DONE" is received:
   - Receive a packet and extract its frame number.
   - With a 20% probability, simulate packet loss by silently dropping it.
   - If the frame number matches expected:
     - Accept the frame, send "ACK <frame>", and increment expected by 1.
   - Otherwise (out-of-order frame):
     - Discard the frame (Go-Back-N does not buffer future frames) and re-send
       the cumulative acknowledgment for the last in-order frame (expected - 1).
4. Close the socket and clean up resources.

================================================================================
EXPLANATION
================================================================================
This receiver enforces Go-Back-N's receive window size of 1: only the exact next
in-order frame is accepted, and any out-of-order frame is discarded.

1. Setup & Simulated Loss:
   After binding UDP port `9006` and seeding `rand()`, `expected` starts at `1`.
   On each received datagram, `sscanf(buf, "FRAME %d", &f)` extracts the frame
   index. `rand() % 5 == 0` drops ~20% of frames without sending an ACK.

2. In-Order vs Out-of-Order Handling:
   - If `f == expected`, the receiver prints `"Accepted Frame ..."`, sends
     `"ACK " + to_string(f)` back to `cli`, and increments `expected++`.
   - If `f != expected` (for example, Frame 3 arrives after Frame 2 was dropped),
     the receiver refuses to store Frame 3. Instead, it discards Frame 3 and
     sends `"ACK " + to_string(expected - 1)` (i.e., `ACK 1`). This cumulative
     ACK tells the sender everything up to `1` is safe and Frame `2` onward must
     be resent.
================================================================================
*/
