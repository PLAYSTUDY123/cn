#include "../Socket.h"

#include <bitset>
#include <iostream>

using namespace std;

constexpr const char* RECEIVER_IP = "127.0.0.1";
constexpr int PORT = 5050;

int main() try {
    cout << "Enter a character: ";
    string token;
    if (!(cin >> token)) return 1;
    u16string characters = toUtf16(token);
    char16_t ch = characters.at(0);
    int ascii = ch;

    // h[1..11] holds the codeword. Position 1 is the RIGHTMOST bit.
    int h[12]{};

    // 1) Put the 7 data bits in the non-parity positions, LSB first.
    for (int pos = 1; pos <= 11; pos++) {
        if (pos == 1 || pos == 2 || pos == 4 || pos == 8) continue;
        h[pos] = ascii % 2;
        ascii = ascii / 2;
    }

    // 2) Parity bit p checks every position whose binary has p's bit set.
    for (int p = 1; p <= 8; p *= 2) {
        int count = 0;
        for (int pos = 1; pos <= 11; pos++) {
            if ((pos & p) != 0 && pos != p) count += h[pos];
        }
        h[p] = count % 2;
    }

    string code;
    for (int pos = 11; pos >= 1; pos--) code += '0' + h[pos];
    string bits = bitset<16>(ch).to_string();
    bits.erase(0, bits.find('1'));
    size_t firstLength = (ch >= 0xd800 && ch <= 0xdbff) ? 2 : 1;
    cout << "7-bit ASCII of '" << toUtf8(characters.substr(0, firstLength)) << "' : "
              << (bits.empty() ? "0" : bits) << '\n';
    cout << "Hamming code (pos 11..1): " << code << '\n';

    // 3) Simulate a channel error.
    cout << "Enter bit position to flip (1-11, 0 = no error): ";
    int e;
    if (!(cin >> e)) return 1;
    if (e >= 1 && e <= 11) {
        h[e] = 1 - h[e];
        code.clear();
        for (int pos = 11; pos >= 1; pos--) code += '0' + h[pos];
    }
    cout << "Sending : " << code << endl;

    // 4) Send over TCP.
    Socket socket = connectTcp(RECEIVER_IP, PORT);
    writeUTF(socket, code);
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
