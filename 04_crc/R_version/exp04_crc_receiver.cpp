// Experiment 4: CRC Error Detection - Receiver (Peer 2)
// Windows: g++ exp04_crc_receiver.cpp -lws2_32 -o rx4
// Wireshark filter: udp.port == 9004
#include <iostream>
#include <sstream>
#include <string>
#include <winsock2.h>
using namespace std;

string xorDiv(string data, const string& gen) {
    int n = data.size(), m = gen.size();
    for (int i = 0; i <= n - m; i++) {
        if (data[i] == '1') {
            for (int j = 0; j < m; j++)
                data[i + j] = (data[i + j] == gen[j]) ? '0' : '1';
        }
    }
    return data.substr(n - m + 1);
}

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in addr{}, cli{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(9004);

    bind(sock, (sockaddr*)&addr, sizeof(addr));
    cout << "CRC Receiver listening on UDP port 9004...\n";

    char buf[512] = {0};
    int len = sizeof(cli);
    int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&cli, &len);
    if (n > 0) {
        string frame, gen;
        stringstream ss(buf);
        ss >> frame >> gen;

        string rem = xorDiv(frame, gen);
        bool err = false;
        for (char c : rem) if (c == '1') err = true;
        cout << "Received Frame: " << frame << " | Remainder: " << rem << "\n";

        string reply = err ? "NACK: Error Detected" : "ACK: No Error";
        cout << reply << "\n";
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
Function mod2Divide(dividend, divisor):
    Perform modulo-2 XOR long division and return the trailing remainder bits.

Main:
1. Initialize the network socket subsystem, create a UDP socket, and bind it to
   port 9004.
2. Wait for an incoming datagram from the sender containing the transmitted
   codeword and generator polynomial.
3. Extract the received frame and the generator string.
4. Divide the received frame directly by the generator using mod2Divide (without
   appending extra zeros).
5. Inspect every bit of the resulting remainder:
   - If all remainder bits are '0', no error occurred; prepare "ACK: No Error".
   - If any bit is '1', corruption occurred in transit; prepare "NACK: Error Detected".
6. Display the received frame, remainder, and status, send the ACK/NACK reply
   back to the sender, and close the socket.

================================================================================
EXPLANATION
================================================================================
This receiver listens on UDP port 9004, checks incoming frames via CRC modulo-2
division, and notifies the sender whether the frame arrived intact or corrupted.

1. Listening & Parsing:
   The program initializes Winsock, creates a UDP socket, and binds it to port
   `9004` on `INADDR_ANY`. When `recvfrom()` receives the packet, `cli` captures
   the sender's IP and port so a reply can be sent back. `stringstream ss(buf)`
   splits the incoming whitespace-separated payload into `frame` (the received
   codeword) and `gen` (the generator polynomial).

2. Remainder Check (`xorDiv`):
   Unlike the sender, the receiver does NOT append zeros to `frame` because the
   received frame already includes the `(m - 1)`-bit CRC appended by the sender.
   Running `xorDiv(frame, gen)` checks whether `frame` is still an exact multiple
   of `gen`.

3. Interpreting the Outcome:
   The loop scans every character of `rem`. If every bit is `'0'` (`err == false`),
   the frame passed verification and the receiver replies `"ACK: No Error"`. If
   even one `'1'` appears (`err == true`), a bit error occurred somewhere in the
   frame; CRC detects the error (unlike Hamming, it does not locate/fix the bit)
   and sends `"NACK: Error Detected"` back via `sendto()` before closing.
================================================================================
*/
