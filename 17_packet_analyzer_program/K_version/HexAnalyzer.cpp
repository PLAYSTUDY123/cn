#include <cctype>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// Read 1, 2 or 4 bytes as an unsigned number (network order = big-endian).
int u8(const vector<unsigned char>& b, size_t i) {
    return b.at(i);
}

int u16(const vector<unsigned char>& b, size_t i) {
    return (u8(b, i) << 8) | u8(b, i + 1);
}

uint32_t u32(const vector<unsigned char>& b, size_t i) {
    return (static_cast<uint32_t>(u16(b, i)) << 16) | u16(b, i + 2);
}

string hexField(int value, int width) {
    ostringstream out;
    out << hex << setfill('0') << setw(width) << value;
    return out.str();
}

// 6 bytes -> aa:bb:cc:dd:ee:ff
string mac(const vector<unsigned char>& b, size_t i) {
    string s;
    for (int k = 0; k < 6; k++) {
        s += hexField(u8(b, i + k), 2);
        if (k < 5) s += ':';
    }
    return s;
}

// 4 bytes -> 192.168.0.1
string ip(const vector<unsigned char>& b, size_t i) {
    return to_string(u8(b, i)) + "." + to_string(u8(b, i + 1)) + "."
         + to_string(u8(b, i + 2)) + "." + to_string(u8(b, i + 3));
}

int main() try {
    cout << "Paste the hex stream of one Ethernet frame:\n";
    string line, digits;
    if (!getline(cin, line)) return 1;
    for (unsigned char ch : line) {
        if (isxdigit(ch)) digits += static_cast<char>(ch);  // drop spaces/colons
    }

    // Hex text -> bytes (2 hex chars = 1 byte).
    vector<unsigned char> b(digits.size() / 2);
    for (size_t i = 0; i < b.size(); i++) {
        b[i] = static_cast<unsigned char>(stoi(digits.substr(2 * i, 2), nullptr, 16));
    }

    // 1. Ethernet header: 14 bytes.
    cout << "\n--- Ethernet ---\n";
    cout << "Destination MAC : " << mac(b, 0) << '\n';
    cout << "Source MAC      : " << mac(b, 6) << '\n';
    int type = u16(b, 12);
    cout << "EtherType       : 0x" << hexField(type, 4) << '\n';

    if (type != 0x0800) {
        cout << "Not IPv4, stopping here.\n";
        return 0;
    }

    // 2. IPv4 header: starts at byte 14.
    size_t p = 14;
    int ihl = (u8(b, p) & 0x0f) * 4;          // header length in bytes
    if (ihl < 20 || p + ihl > b.size()) throw runtime_error("Invalid IPv4 header length");
    int proto = u8(b, p + 9);
    cout << "\n--- IPv4 ---\n";
    cout << "Version         : " << (u8(b, p) >> 4) << '\n';
    cout << "Header length   : " << ihl << " bytes\n";
    cout << "Total length    : " << u16(b, p + 2) << '\n';
    cout << "TTL             : " << u8(b, p + 8) << '\n';
    cout << "Protocol        : " << proto
              << (proto == 6 ? " (TCP)" : proto == 17 ? " (UDP)" : "") << '\n';
    cout << "Source IP       : " << ip(b, p + 12) << '\n';
    cout << "Destination IP  : " << ip(b, p + 16) << '\n';

    // 3. Transport header: starts right after the IP header.
    size_t t = p + ihl;
    if (proto == 6) {
        int flags = u8(b, t + 13);
        string f;
        if (flags & 0x20) f += "URG ";
        if (flags & 0x10) f += "ACK ";
        if (flags & 0x08) f += "PSH ";
        if (flags & 0x04) f += "RST ";
        if (flags & 0x02) f += "SYN ";
        if (flags & 0x01) f += "FIN ";
        cout << "\n--- TCP ---\n";
        cout << "Source port     : " << u16(b, t) << '\n';
        cout << "Destination port: " << u16(b, t + 2) << '\n';
        cout << "Sequence no.    : " << u32(b, t + 4) << '\n';
        cout << "Ack no.         : " << u32(b, t + 8) << '\n';
        cout << "Header length   : " << (u8(b, t + 12) >> 4) * 4 << " bytes\n";
        cout << "Flags           : " << f << '\n';
        cout << "Window size     : " << u16(b, t + 14) << '\n';
    } else if (proto == 17) {
        cout << "\n--- UDP ---\n";
        cout << "Source port     : " << u16(b, t) << '\n';
        cout << "Destination port: " << u16(b, t + 2) << '\n';
        cout << "Length          : " << u16(b, t + 4) << '\n';
        cout << "Checksum        : 0x" << hexField(u16(b, t + 6), 4) << '\n';
    } else {
        cout << "Not TCP/UDP.\n";
    }
} catch (const out_of_range&) {
    cerr << "Frame is too short for its headers\n";
    return 1;
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
