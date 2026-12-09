// Experiment 7: Selective Repeat Sliding Window Protocol - Receiver (Peer 2)
// Windows: g++ exp07_selective_repeat_receiver.cpp -lws2_32 -o rx7
// Wireshark filter: udp.port == 9007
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
    addr.sin_port = htons(9007);

    bind(sock, (sockaddr*)&addr, sizeof(addr));
    cout << "Selective Repeat Receiver listening on UDP port 9007...\n";

    char buf[128];
    int len = sizeof(cli);

    while (true) {
        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&cli, &len);
        if (n <= 0) break;
        buf[n] = '\0';
        if (string(buf) == "DONE") { cout << "Transmission complete.\n"; break; }

        int f = 0;
        sscanf(buf, "FRAME %d", &f);

        if (rand() % 4 == 0) { // Simulate 25% loss -> send NACK
            cout << "Frame " << f << " corrupted/lost -> sending NACK " << f << "\n";
            string nack = "NACK " + to_string(f);
            sendto(sock, nack.c_str(), (int)nack.size(), 0, (sockaddr*)&cli, len);
        } else {
            cout << "Buffered/Accepted Frame " << f << " -> sending ACK " << f << "\n";
            string ack = "ACK " + to_string(f);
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
   UDP socket, and bind it to port 9007.
2. Loop until "DONE" is received:
   - Read an incoming frame packet and parse its frame number.
   - With a 25% probability, simulate frame corruption/loss and immediately send
     a negative acknowledgment ("NACK <frame>") requesting only that frame.
   - Otherwise, accept/buffer the frame regardless of whether earlier frames
     were missed, and send an individual acknowledgment ("ACK <frame>").
3. Close the socket and release resources.

================================================================================
EXPLANATION
================================================================================
This receiver models Selective Repeat's multi-frame receive buffer, where every
frame is acknowledged or negatively acknowledged independently.

1. Setup & Frame Parsing:
   The program initializes Winsock, seeds `rand()`, binds UDP port `9007` on
   `INADDR_ANY`, and loops reading incoming datagrams with `recvfrom()`. When
   `"DONE"` arrives, it prints `"Transmission complete."` and exits cleanly.
   Otherwise `sscanf(buf, "FRAME %d", &f)` extracts the frame number `f`.

2. Individual ACK vs NACK:
   - With 25% probability (`rand() % 4 == 0`), the receiver simulates a corrupted
     or lost frame and sends `"NACK " + to_string(f)` directly to `cli`. Unlike
     Go-Back-N's silent drop, an explicit NACK immediately tells the sender which
     specific frame failed.
   - In the remaining 75% of cases, the receiver buffers/accepts Frame `f` (even
     if an earlier frame was NACKed) and sends `"ACK " + to_string(f)`. This
     individual acknowledgment lets the sender skip `f` during future retransmissions.
================================================================================
*/
