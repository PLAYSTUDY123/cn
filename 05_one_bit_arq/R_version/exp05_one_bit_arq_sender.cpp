// Experiment 5: One-Bit Sliding Window ARQ - Sender (Peer 1)
// Windows: g++ exp05_one_bit_arq_sender.cpp -lws2_32 -o tx5
// Wireshark filter: udp.port == 9005
#include <iostream>
#include <string>
#include <cstdio>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    int totalFrames;
    cout << "Enter number of frames to send: ";
    cin >> totalFrames;

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    DWORD timeout = 1000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));

    sockaddr_in srv{};
    srv.sin_family = AF_INET;
    srv.sin_addr.s_addr = inet_addr("127.0.0.1");
    srv.sin_port = htons(9005);

    int seq = 0, frame = 1;
    char buf[128];
    int len = sizeof(srv);

    while (frame <= totalFrames) {
        string pkt = "FRAME " + to_string(frame) + " SEQ " + to_string(seq);
        cout << "Sending: " << pkt << "\n";
        sendto(sock, pkt.c_str(), (int)pkt.size(), 0, (sockaddr*)&srv, sizeof(srv));

        int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&srv, &len);
        if (n > 0) {
            buf[n] = '\0';
            int ackSeq = -1;
            sscanf(buf, "ACK %d", &ackSeq);
            if (ackSeq == 1 - seq) {
                cout << "Received: " << buf << "\n";
                seq = 1 - seq;
                frame++;
            }
        } else {
            cout << "Timeout! Retransmitting Frame " << frame << "...\n";
        }
    }

    sendto(sock, "DONE", 4, 0, (sockaddr*)&srv, sizeof(srv));
    cout << "All frames sent!\n";

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Initialize the network socket subsystem and ask the user how many frames to
   transmit.
2. Create a UDP socket, configure a 1-second receive timeout so lost packets
   do not block forever, and set the receiver's address (port 9005).
3. Start with sequence number = 0 and current frame index = 1.
4. Repeat while current frame index <= total frames:
   - Build and send a packet containing the frame number and current sequence bit.
   - Wait for an acknowledgment packet (up to 1 second).
   - If an ACK arrives:
     - Check whether the acknowledged next-expected sequence equals (1 - seq).
     - If it matches, flip the sequence bit (0 <-> 1) and advance to the next frame.
     - Otherwise ignore the stale ACK and re-send on the next pass.
   - If the wait times out without an ACK:
     - Log a timeout and keep both frame index and sequence bit unchanged so the
       same frame is retransmitted.
5. After all frames are acknowledged, send a "DONE" control message to stop the
   receiver and close the socket.

================================================================================
EXPLANATION
================================================================================
This sender implements the One-Bit (Stop-and-Wait) Automatic Repeat Request (ARQ)
protocol over UDP, where at most one unacknowledged frame can be in transit.

1. Setup & Retransmission Timer:
   After initializing Winsock and reading `totalFrames`, the program creates a
   UDP socket and applies `SO_RCVTIMEO` with `timeout = 1000` milliseconds. Because
   UDP is connectionless and unreliable, `recvfrom()` normally blocks indefinitely
   if a packet or ACK disappears. Setting this socket timeout converts `recvfrom()`
   into the sender's ARQ retransmission timer.

2. Stop-and-Wait Transmission Loop:
   `seq` alternates between `0` and `1`, while `frame` counts from `1` up to
   `totalFrames`. In each iteration of the `while` loop, the sender formats
   `"FRAME <frame> SEQ <seq>"` and sends it to `127.0.0.1:9005` via `sendto()`.

3. Validating ACKs vs Handling Timeouts:
   - If `recvfrom()` returns `n > 0`, `sscanf()` extracts `ackSeq` from `"ACK %d"`.
     In 1-bit ARQ, the receiver sends the *next* sequence number it expects (`1 - seq`).
     Matching `ackSeq == 1 - seq` confirms the frame was accepted, so the sender
     toggles `seq = 1 - seq` and increments `frame++`.
   - If `recvfrom()` returns `<= 0` (the 1-second timer expired), the `else` branch
     prints `"Timeout! Retransmitting..."` without advancing `frame` or `seq`, so
     the loop immediately resends the identical frame and sequence bit.

4. Shutdown:
   Once `frame > totalFrames`, the sender transmits `"DONE"` so the receiver knows
   no more frames are coming, then closes the socket and cleans up Winsock.
================================================================================
*/
