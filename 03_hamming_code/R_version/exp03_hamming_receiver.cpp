// Experiment 3: Hamming Code (12,8) Error Detection & Correction - Receiver (Peer 2)
// Windows: g++ exp03_hamming_receiver.cpp -lws2_32 -o rx3
// Wireshark filter: udp.port == 9003
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in addr{}, cli{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(9003);

    bind(sock, (sockaddr*)&addr, sizeof(addr));
    cout << "Hamming Receiver listening on UDP port 9003...\n";

    char buf[64] = {0};
    int len = sizeof(cli);
    int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&cli, &len);
    if (n >= 12) {
        int h[13] = {0};
        for (int i = 1; i <= 12; i++) h[i] = buf[i - 1] - '0';
        cout << "Received 12-bit code: " << string(buf, 12) << "\n";

        int syndrome = 0;
        for (int p = 1; p <= 8; p *= 2) {
            int parity = 0;
            for (int i = 1; i <= 12; i++)
                if (i & p) parity ^= h[i];
            if (parity != 0) syndrome += p;
        }

        string reply;
        if (syndrome == 0) {
            cout << "No error detected.\n";
            reply = "ACK: No error";
        } else {
            cout << "Error detected at bit position: " << syndrome << " -> correcting.\n";
            h[syndrome] ^= 1;
            reply = "ACK: Corrected bit " + to_string(syndrome);
        }

        int dataPos[8] = {3, 5, 6, 7, 9, 10, 11, 12};
        int decoded = 0;
        for (int i = 0; i < 8; i++) decoded = decoded * 2 + h[dataPos[i]];
        cout << "Decoded ASCII character: " << (char)decoded << "\n";

        sendto(sock, reply.c_str(), (int)reply.size(), 0, (sockaddr*)&cli, len);
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Initialize the network socket subsystem, create a UDP socket, and bind it to
   listen on port 9003.
2. Wait to receive a 12-bit codeword from the sender and note the sender's address.
3. Parse the received 12 characters ('0'/'1') into a 1-indexed array (positions 1..12).
4. Compute the error syndrome:
   - Initialize syndrome = 0.
   - For each parity group p in {1, 2, 4, 8}, XOR all bits whose position index
     has bit p set.
   - Whenever a group produces odd parity (XOR != 0), add p to syndrome.
5. Check the syndrome:
   - If syndrome == 0: no bit was corrupted; prepare an "ACK: No error" reply.
   - If syndrome != 0: syndrome equals the exact 1-based position of the flipped
     bit; invert that bit to repair the codeword and prepare an ACK noting which
     bit was corrected.
6. Reconstruct the 8-bit ASCII character from the data positions (3, 5, 6, 7, 9,
   10, 11, 12) and print it.
7. Send the reply back to the sender and close the socket.

================================================================================
EXPLANATION
================================================================================
This receiver listens on UDP port 9003, verifies the incoming 12-bit Hamming
codeword, repairs any single-bit error automatically, and decodes the character.

1. Socket Setup & Receiving:
   `WSAStartup` initializes Winsock, `socket(AF_INET, SOCK_DGRAM, 0)` creates a
   UDP socket, and `bind()` attaches it to `INADDR_ANY` on port `9003` so it can
   accept packets on localhost or over a LAN. `recvfrom()` blocks until the
   sender's packet arrives and stores the sender's address inside `cli` so the
   receiver knows where to send the ACK.

2. Syndrome Detection Logic:
   The received characters `'0'` and `'1'` are converted to integers in `h[1..12]`.
   For each parity bit `p` (1, 2, 4, 8), the loop XORs all bits `h[i]` where
   `(i & p) != 0` — including `h[p]` itself. Under even parity, an intact group
   always XORs to `0`. If a single bit at position `k` was flipped, every parity
   group `p` whose binary bit is `1` in `k` evaluates to `1`, so summing those
   `p` values in `syndrome` directly yields `k`!

3. Correction, Decoding & Reply:
   If `syndrome != 0`, toggling `h[syndrome] ^= 1` restores the original bit
   (even if the error occurred in a parity bit itself). Next, the 8 data bits at
   `dataPos[] = {3, 5, 6, 7, 9, 10, 11, 12}` are shifted into `decoded`
   (`decoded = decoded * 2 + h[dataPos[i]]`) to recover the ASCII character.
   Finally, `sendto()` transmits the confirmation string back to `cli`, and the
   socket is closed.
================================================================================
*/
