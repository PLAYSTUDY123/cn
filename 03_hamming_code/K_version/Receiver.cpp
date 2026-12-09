#include "../Socket.h"

#include <bitset>
#include <iostream>

using namespace std;

constexpr int PORT = 5050;

int main() try {
    Socket server = listenTcp(PORT);
    cout << "Waiting for sender on port " << PORT << "..." << endl;
    Socket socket = acceptTcp(server);

    string code = readUTF(socket);
    cout << "Received (pos 11..1): " << code << '\n';
    if (code.size() != 11 || code.find_first_not_of("01") != string::npos) {
        throw runtime_error("Expected an 11-bit codeword");
    }

    // Leftmost char is position 11, rightmost is position 1.
    int h[12]{};
    for (int pos = 1; pos <= 11; pos++) h[pos] = code[11 - pos] - '0';

    // 1) Recheck each parity group. Odd count = that check failed.
    int syndrome = 0;
    for (int p = 1; p <= 8; p *= 2) {
        int count = 0;
        for (int pos = 1; pos <= 11; pos++) {
            if ((pos & p) != 0) count += h[pos];
        }
        if (count % 2 != 0) syndrome += p;
    }

    // 2) Syndrome = position of the wrong bit (0 means no error).
    if (syndrome == 0) {
        cout << "Syndrome = 0 -> no error\n";
    } else {
        cout << "Syndrome = " << syndrome << " -> error at position " << syndrome << '\n';
        if (syndrome > 11) throw runtime_error("Syndrome is outside the codeword");
        h[syndrome] = 1 - h[syndrome];
        string fixed;
        for (int pos = 11; pos >= 1; pos--) fixed += '0' + h[pos];
        cout << "Corrected code      : " << fixed << '\n';
    }

    // 3) Take the data bits back out (position 11 is the MSB).
    int ascii = 0;
    for (int pos = 11; pos >= 1; pos--) {
        if (pos == 1 || pos == 2 || pos == 4 || pos == 8) continue;
        ascii = ascii * 2 + h[pos];
    }
    string bits = bitset<7>(ascii).to_string();
    bits.erase(0, bits.find('1'));
    cout << "Data bits = " << (bits.empty() ? "0" : bits)
              << " -> character '" << static_cast<char>(ascii) << "'\n";
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
