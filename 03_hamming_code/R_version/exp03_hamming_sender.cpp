// Experiment 3: Hamming Code (12,8) Error Detection & Correction - Sender (Peer 1)
// Windows: g++ exp03_hamming_sender.cpp -lws2_32 -o tx3
// Wireshark filter: udp.port == 9003
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2, 2), &wsa);
    char ch;
    cout << "Enter an ASCII character to send: ";
    cin >> ch;

    int ascii = (unsigned char)ch;
    int h[13] = {0};
    int dataPos[8] = {3, 5, 6, 7, 9, 10, 11, 12};
    for (int i = 7; i >= 0; i--) {
        h[dataPos[i]] = ascii % 2;
        ascii /= 2;
    }

    for (int p = 1; p <= 8; p *= 2) {
        int parity = 0;
        for (int i = 1; i <= 12; i++)
            if (i & p) parity ^= h[i];
        h[p] = parity;
    }

    int errPos;
    cout << "Enter bit position to flip (1-12, or 0 for no error): ";
    cin >> errPos;
    if (errPos >= 1 && errPos <= 12) h[errPos] ^= 1;

    string code;
    for (int i = 1; i <= 12; i++) code += char('0' + h[i]);
    cout << "Sending 12-bit Hamming code: " << code << "\n";

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in srv{};
    srv.sin_family = AF_INET;
    srv.sin_addr.s_addr = inet_addr("127.0.0.1");
    srv.sin_port = htons(9003);

    sendto(sock, code.c_str(), (int)code.size(), 0, (sockaddr*)&srv, sizeof(srv));

    char buf[128] = {0};
    int len = sizeof(srv);
    int n = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&srv, &len);
    if (n > 0) cout << "Receiver replied: " << buf << "\n";

    closesocket(sock);
    WSACleanup();
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Initialize the network socket subsystem and read a single ASCII character
   from the user.
2. Prepare a 12-bit Hamming codeword array (1-indexed, positions 1 to 12) filled
   with zeros:
   - Reserve positions 1, 2, 4, and 8 (powers of 2) for parity bits.
   - Convert the 8-bit ASCII code into binary (LSB to MSB) and place the bits
     into the remaining data positions (3, 5, 6, 7, 9, 10, 11, 12).
3. Calculate even parity for each parity position p in {1, 2, 4, 8}:
   - XOR all codeword bits whose position index has the bit p set in binary.
   - Store the resulting parity bit at position p.
4. Ask the user whether to inject a 1-bit error (position 1..12, or 0 for none).
   - If a valid position is chosen, invert that bit to simulate channel noise.
5. Convert the 12 bits into a string, create a UDP socket targeting the receiver
   at port 9003, and transmit the codeword.
6. Wait for the receiver's reply message, print it, and release socket resources.

================================================================================
EXPLANATION
================================================================================
This sender program encodes an 8-bit ASCII character into a 12-bit Hamming(12, 8)
codeword capable of single-bit error correction and transmits it over UDP.

1. Why 4 Parity Bits for 8 Data Bits?
   By Hamming's inequality (2^r >= m + r + 1), encoding m = 8 data bits requires
   r = 4 redundant parity bits because 2^4 = 16 >= 8 + 4 + 1 = 13. That produces
   an 8 + 4 = 12-bit codeword stored in array `h[1..12]` (index 0 is unused so bit
   positions naturally start at 1).

2. Placing the Data Bits:
   `(unsigned char)ch` safely obtains the 0..255 ASCII value. The loop runs from
   `i = 7` down to `0`, using `ascii % 2` and `ascii /= 2` to extract bits from
   least-significant to most-significant and store them at `dataPos[] =
   {3, 5, 6, 7, 9, 10, 11, 12}`. Thus `h[3]` holds the MSB and `h[12]` holds the LSB.

3. Computing Even Parity (`p = 1, 2, 4, 8`):
   Each parity bit `p` protects every bit position `i` where `(i & p) != 0`.
   For example, `p = 1` checks all odd positions (1, 3, 5, 7, 9, 11); `p = 2`
   checks positions 2, 3, 6, 7, 10, 11; and so on. Since `h[p]` starts at `0`,
   XORing every matching `h[i]` yields the exact even-parity value for `h[p]`.

4. Error Simulation & UDP Transmission:
   If the user enters `errPos` between 1 and 12, `h[errPos] ^= 1` flips that bit
   before building the 12-character string `code`. The program then initializes
   Winsock (`WSAStartup`), creates a UDP datagram socket (`SOCK_DGRAM`), sends
   `code` via `sendto()` to `127.0.0.1:9003`, blocks on `recvfrom()` to display
   the receiver's ACK/correction reply, and cleans up with `closesocket`/`WSACleanup`.
================================================================================
*/
