// Experiment 5: One-Bit Sliding Window ARQ - Receiver (Peer 2)
// Windows: g++ exp05_one_bit_arq_receiver.cpp -lws2_32 -o rx5
// Wireshark filter: udp.port == 9005
#include <iostream>
#include <sstream>
#include <string>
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
    addr.sin_port = htons(9005);

    bind(sock, (sockaddr*)&addr, sizeof(addr));
    cout << "One-Bit ARQ Receiver listening on UDP port 9005...\n";

    int expectedSeq = 0;
    char buf[128];
    int len = sizeof(cli);

    while (true) {
        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&cli, &len);
        if (n <= 0) break;
        buf[n] = '\0';
        if (string(buf) == "DONE") { cout << "Transmission complete.\n"; break; }

        int frameNo, seq;
        sscanf(buf, "FRAME %d SEQ %d", &frameNo, &seq);

        if (rand() % 4 == 0) { // Simulate 25% ACK/Frame loss
            cout << "Simulated drop of Frame " << frameNo << " (Seq=" << seq << ")\n";
            continue;
        }

        if (seq == expectedSeq) {
            cout << "Accepted Frame " << frameNo << " (Seq=" << seq << ")\n";
            expectedSeq = 1 - expectedSeq;
        } else {
            cout << "Duplicate Frame " << frameNo << " (Seq=" << seq << "), re-sending ACK\n";
        }

        string ack = "ACK " + to_string(expectedSeq);
        sendto(sock, ack.c_str(), (int)ack.size(), 0, (sockaddr*)&cli, len);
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
   UDP socket, and bind it to port 9005.
2. Set the expected incoming sequence bit to 0.
3. Continuously wait for packets from the sender:
   - If the packet is "DONE" or an error occurs, exit the loop.
   - Extract the frame number and sequence bit from the message.
   - With a 25% probability, simulate a network drop by discarding the frame
     silently without sending an ACK, then wait for the next packet.
   - If the received sequence bit matches the expected bit:
     - Accept the frame and flip the expected bit (0 <-> 1).
   - Otherwise:
     - Recognize it as a duplicate retransmission and do not accept it again.
   - Send an ACK carrying the updated expected sequence bit back to the sender.
4. Close the socket and release network resources.

================================================================================
EXPLANATION
================================================================================
This receiver pairs with the One-Bit ARQ sender on UDP port 9005, simulating
unreliable channel drops and preventing duplicate frame delivery using a 1-bit
sequence number.

1. Initialization & Listening:
   `srand((unsigned)time(NULL))` seeds the pseudo-random generator so packet drops
   vary on every run. The UDP socket binds to `INADDR_ANY` on port `9005`, and
   `expectedSeq` starts at `0` to match the sender's initial frame.

2. Simulating Channel Loss (`rand() % 4 == 0`):
   Because localhost (`127.0.0.1`) almost never drops packets naturally, the
   receiver intentionally drops roughly 1 in 4 incoming frames (`continue` skips
   sending an ACK). That forces the sender's 1-second timeout to fire and triggers
   retransmission so ARQ recovery can be observed live and in Wireshark.

3. Duplicate Detection & Acknowledgment:
   - When `seq == expectedSeq`, the frame is genuinely new: the receiver prints
     `"Accepted Frame ..."` and toggles `expectedSeq = 1 - expectedSeq`.
   - When `seq != expectedSeq`, the sender timed out on a lost ACK and resent a
     frame that was already accepted. The receiver skips delivery (`Duplicate Frame`)
     but STILL sends `"ACK <expectedSeq>"` back to `cli` so the sender can proceed
     to the next frame.
================================================================================
*/
