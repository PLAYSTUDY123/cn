#include "../Socket.h"

#include <iostream>

using namespace std;

constexpr const char* RECEIVER_IP = "127.0.0.1";
constexpr int PORT = 5050;

// Mod-2 (XOR) long division. Returns the last gen.size() - 1 bits.
string divide(string r, const string& gen) {
    for (size_t i = 0; i + gen.size() <= r.size(); i++) {
        if (r[i] == '1') {
            for (size_t j = 0; j < gen.size(); j++) {
                r[i + j] = (r[i + j] == gen[j]) ? '0' : '1';
            }
        }
    }
    return r.substr(r.size() - (gen.size() - 1));
}

int main() try {
    string data, gen;
    cout << "Enter data bits: ";
    if (!(cin >> data)) return 1;
    cout << "Enter generator (divisor): ";
    if (!(cin >> gen)) return 1;

    // 1) Append (n - 1) zeros, divide, append the remainder.
    string padded = data + string(gen.size() - 1, '0');
    string crc = divide(padded, gen);
    string codeword = data + crc;
    cout << "Data + zeros : " << padded << '\n';
    cout << "CRC remainder: " << crc << '\n';
    cout << "Codeword     : " << codeword << '\n';

    // 2) Simulate a channel error.
    cout << "Enter bit position to flip (1 = leftmost, 0 = no error): ";
    int e;
    if (!(cin >> e)) return 1;
    string sent = codeword;
    if (e >= 1 && static_cast<size_t>(e) <= sent.size()) {
        sent[e - 1] = (sent[e - 1] == '0') ? '1' : '0';
    }

    // 3) Send generator + codeword over TCP, then wait for ACK / NAK.
    Socket socket = connectTcp(RECEIVER_IP, PORT);
    writeUTF(socket, gen);
    writeUTF(socket, sent);
    cout << "Sent         : " << sent << endl;

    string reply = readUTF(socket);
    cout << "Receiver says: " << reply << '\n';
    if (reply == "NAK") {
        writeUTF(socket, codeword);
        cout << "Resent       : " << codeword << endl;
        cout << "Receiver says: " << readUTF(socket) << '\n';
    }
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
