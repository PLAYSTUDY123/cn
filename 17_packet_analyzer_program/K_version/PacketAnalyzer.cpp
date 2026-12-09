#include <filesystem>
#include <fstream>
#include <iterator>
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

// Unlike frame fields, pcap header fields may be little-endian.
uint32_t pcap32(const vector<unsigned char>& b, size_t i, bool littleEndian) {
    if (!littleEndian) return u32(b, i);
    return (static_cast<uint32_t>(u8(b, i + 3)) << 24)
         | (u8(b, i + 2) << 16) | (u8(b, i + 1) << 8) | u8(b, i);
}

void analyze(const vector<unsigned char>& b) {
    // Ethernet header: 14 bytes.
    int type = u16(b, 12);
    cout << "Ethernet : dst " << mac(b, 0) << "  src " << mac(b, 6)
              << "  type 0x" << hexField(type, 4) << '\n';

    if (type != 0x0800) {
        cout << "Not IPv4, skipped.\n";
        return;
    }

    // IPv4 header: starts after the 14-byte Ethernet header.
    size_t ipStart = 14;
    int ihl = (u8(b, ipStart) & 0x0f) * 4;
    if (ihl < 20 || ipStart + ihl > b.size()) throw runtime_error("Invalid IPv4 header length");
    int proto = u8(b, ipStart + 9);
    cout << "IPv4     : version " << (u8(b, ipStart) >> 4)
              << "  header " << ihl << " bytes"
              << "  total length " << u16(b, ipStart + 2)
              << "  TTL " << u8(b, ipStart + 8)
              << "  protocol " << proto << '\n';
    cout << "           " << ip(b, ipStart + 12) << " -> " << ip(b, ipStart + 16) << '\n';

    // Transport header: starts after the IP header.
    size_t t = ipStart + ihl;
    if (proto == 6) {
        int flags = u8(b, t + 13);
        string f;
        if (flags & 0x20) f += "URG ";
        if (flags & 0x10) f += "ACK ";
        if (flags & 0x08) f += "PSH ";
        if (flags & 0x04) f += "RST ";
        if (flags & 0x02) f += "SYN ";
        if (flags & 0x01) f += "FIN ";
        if (!f.empty()) f.pop_back();
        cout << "TCP      : port " << u16(b, t) << " -> " << u16(b, t + 2)
                  << "  seq " << u32(b, t + 4)
                  << "  ack " << u32(b, t + 8) << '\n';
        cout << "           flags [" << f << "]  window " << u16(b, t + 14)
                  << "  header " << (u8(b, t + 12) >> 4) * 4 << " bytes\n";
    } else if (proto == 17) {
        cout << "UDP      : port " << u16(b, t) << " -> " << u16(b, t + 2)
                  << "  length " << u16(b, t + 4)
                  << "  checksum 0x" << hexField(u16(b, t + 6), 4) << '\n';
    } else {
        cout << "Not TCP/UDP, skipped.\n";
    }
}

int main() try {
    cout << "Enter pcap file name: ";
    string fileName;
    if (!getline(cin, fileName)) return 1;
    size_t first = fileName.find_first_not_of(" \t\r\n");
    if (first == string::npos) return 1;
    fileName = fileName.substr(first, fileName.find_last_not_of(" \t\r\n") - first + 1);
    ifstream file(filesystem::u8path(fileName), ios::binary);
    if (!file) throw runtime_error("Could not open " + fileName);
    vector<unsigned char> b((istreambuf_iterator<char>(file)),
                                 istreambuf_iterator<char>());

    // 1. Pcap global header (24 bytes). The magic number tells the byte order.
    uint32_t magic = u32(b, 0);
    bool littleEndian = (magic == 0xd4c3b2a1);
    if (!littleEndian && magic != 0xa1b2c3d4) {
        cout << "Not a pcap file. Save it as 'Wireshark/tcpdump - pcap', not pcapng.\n";
        return 0;
    }

    uint32_t linkType = pcap32(b, 20, littleEndian);
    if (linkType != 1) {
        cout << "Link type " << linkType
                  << " is not Ethernet. Capture on Wi-Fi/Ethernet, not loopback.\n";
        return 0;
    }

    // 2. Packets: each one = 16-byte record header + the frame bytes.
    size_t pos = 24;
    int count = 0;
    while (b.size() - pos >= 16) {
        uint32_t capLen = pcap32(b, pos + 8, littleEndian);
        size_t p = pos + 16;
        if (capLen > b.size() - p) throw runtime_error("Truncated pcap record");
        count++;
        cout << "\n========== Packet " << count << " (" << capLen << " bytes) ==========\n";
        vector<unsigned char> frame(b.begin() + p, b.begin() + p + capLen);
        analyze(frame);
        pos = p + capLen;                    // jump to the next packet
    }

    cout << "\nTotal packets: " << count << '\n';
} catch (const out_of_range&) {
    cerr << "Capture is too short for its headers\n";
    return 1;
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
