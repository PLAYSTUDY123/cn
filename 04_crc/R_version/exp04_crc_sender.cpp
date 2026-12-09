// Experiment 4: CRC Error Detection - Sender (Peer 1)
// Windows: g++ exp04_crc_sender.cpp -lws2_32 -o tx4
// Wireshark filter: udp.port == 9004
#include <iostream>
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
    string data, gen;
    cout << "Enter binary data (e.g., 1101011011): ";
    cin >> data;
    cout << "Enter generator (e.g., 10011): ";
    cin >> gen;

    string crc = xorDiv(data + string(gen.size() - 1, '0'), gen);
    string codeword = data + crc;
    cout << "CRC: " << crc << " | Codeword: " << codeword << "\n";

    int flip;
    cout << "Flip bit position (1-" << codeword.size() << ", or 0 for none): ";
    cin >> flip;
    if (flip >= 1 && flip <= (int)codeword.size())
        codeword[flip - 1] = (codeword[flip - 1] == '0') ? '1' : '0';

    string payload = codeword + " " + gen;
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in srv{};
    srv.sin_family = AF_INET;
    srv.sin_addr.s_addr = inet_addr("127.0.0.1");
    srv.sin_port = htons(9004);

    sendto(sock, payload.c_str(), (int)payload.size(), 0, (sockaddr*)&srv, sizeof(srv));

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
Function mod2Divide(dividend, divisor):
    1. Slide across dividend from left to right while enough bits remain for divisor.
    2. Whenever the leading bit of the current window is '1', XOR the window bits
       with the divisor (same bit -> '0', different bit -> '1').
    3. Return the trailing (length(divisor) - 1) bits as the CRC remainder.

Main:
1. Initialize the network socket subsystem and read the binary message and the
   generator polynomial from the user.
2. Append (length(generator) - 1) zero bits to the end of the message.
3. Run mod2Divide on the padded message and generator to obtain the CRC remainder.
4. Form the transmitted codeword by appending the CRC remainder to the original
   message (replacing the temporary zeros).
5. Prompt the user for an optional 1-based bit position to flip to simulate
   transmission noise; if non-zero, invert that bit in the codeword.
6. Package the codeword and generator together, send them over UDP to port 9004,
   wait for the receiver's ACK or NACK response, print it, and close the socket.

================================================================================
EXPLANATION
================================================================================
This sender implements Cyclic Redundancy Check (CRC) encoding and sends the
resulting frame over a UDP socket to demonstrate error detection.

1. How `xorDiv` Works (Modulo-2 Long Division):
   In CRC arithmetic, bitstrings represent binary polynomials where subtraction is
   simply bitwise XOR (no carries or borrows). `xorDiv` takes a copy of the
   dividend string (`data`) and scans from index `0` to `n - m`. Whenever `data[i]`
   is `'1'`, it XORs the `m`-bit generator `gen` onto `data[i .. i + m - 1]`. When
   `data[i]` is `'0'`, no subtraction is needed and the window shifts right. At
   the end, the last `m - 1` characters are the remainder.

2. Generating the Codeword:
   If `gen` has `m` bits (degree `m - 1`), the sender pads `data` with
   `string(gen.size() - 1, '0')` and calls `xorDiv()` to compute the `(m - 1)`-bit
   `crc`. Appending `crc` to the original `data` ensures that `codeword` is
   cleanly divisible by `gen` (modulo-2 division yields an all-zero remainder).

3. Channel Error Injection & Networking:
   The user can enter `0` for clean transmission or a 1-based index `flip` to
   corrupt a bit (`'0' <-> '1'`). Because the receiver needs the same divisor to
   check the frame, `payload` combines `codeword + " " + gen`. Winsock sends
   this payload over UDP port `9004` via `sendto()`, waits on `recvfrom()` for
   either `"ACK: No Error"` or `"NACK: Error Detected"`, and prints the reply.
================================================================================
*/
