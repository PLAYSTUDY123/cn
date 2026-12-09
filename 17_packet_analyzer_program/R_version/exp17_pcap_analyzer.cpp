// Experiment 17: Analyze Ethernet, IPv4, TCP, and UDP from a Wireshark .pcap file
// Save in Wireshark as: File -> Save As -> "Wireshark/tcpdump/... - pcap (*.pcap)"
#include <iostream>
#include <fstream>
using namespace std;

int to16(unsigned char a, unsigned char b) { return a * 256 + b; }

void printMAC(unsigned char* p) {
    for (int i = 0; i < 6; i++)
        cout << hex << (int)p[i] << (i < 5 ? ":" : "");
    cout << dec;
}

void printIP(unsigned char* p) {
    cout << (int)p[0] << "." << (int)p[1] << "." << (int)p[2] << "." << (int)p[3];
}

int main() {
    char filename[100];
    cout << "Enter .pcap file name: ";
    cin >> filename;

    ifstream in(filename, ios::binary);
    if (!in) { cout << "Cannot open file!\n"; return 1; }

    unsigned char hdr[24], pktHdr[16], data[65536];
    in.read((char*)hdr, 24); // skip 24-byte global header

    int total = 0, ipv4 = 0, tcp = 0, udp = 0;

    while (in.read((char*)pktHdr, 16)) {
        int len = pktHdr[8] + pktHdr[9] * 256 + pktHdr[10] * 65536;
        if (!in.read((char*)data, len)) break;
        total++;

        if (len < 14) continue;
        cout << "\n=== Packet #" << total << " (" << len << " bytes) ===\n";

        // 1. Ethernet (14 bytes)
        cout << "[Ethernet] Dst MAC: "; printMAC(data);
        cout << " | Src MAC: "; printMAC(data + 6);
        int type = to16(data[12], data[13]);
        cout << " | Type: 0x" << hex << type << dec << "\n";

        if (type != 0x0800 || len < 34) continue; // 0x0800 = IPv4
        ipv4++;

        // 2. IPv4
        unsigned char* ip = data + 14;
        int ihl = (ip[0] % 16) * 4;
        int proto = ip[9];
        cout << "[IPv4]     Src IP: "; printIP(ip + 12);
        cout << " | Dst IP: "; printIP(ip + 16);
        cout << " | Protocol: " << proto << "\n";

        if (len < 14 + ihl + 8) continue;
        unsigned char* l4 = ip + ihl;

        // 3. TCP (6) or 4. UDP (17)
        if (proto == 6 && len >= 14 + ihl + 20) {
            tcp++;
            cout << "[TCP]      Src Port: " << to16(l4[0], l4[1])
                 << " | Dst Port: " << to16(l4[2], l4[3]) << "\n";
        } else if (proto == 17) {
            udp++;
            cout << "[UDP]      Src Port: " << to16(l4[0], l4[1])
                 << " | Dst Port: " << to16(l4[2], l4[3])
                 << " | Length: " << to16(l4[4], l4[5]) << "\n";
        }
    }

    cout << "\n=== Summary ===\n"
         << "Total Ethernet: " << total << "\n"
         << "IPv4: " << ipv4 << " | TCP: " << tcp << " | UDP: " << udp << "\n";
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Ask the user for a Wireshark capture filename (.pcap format) and open it in
   binary read mode; exit if opening fails.
2. Read and discard the 24-byte PCAP global file header.
3. Initialize packet counters for total Ethernet frames, IPv4, TCP, and UDP.
4. Repeatedly read each packet record until end-of-file:
   - Read the 16-byte per-packet record header and extract the captured frame
     length (stored in little-endian order at bytes 8..10).
   - Read that many raw frame bytes into memory and increment total count.
   - Ethernet Layer (first 14 bytes):
     - Print 6-byte Destination MAC, 6-byte Source MAC, and 2-byte EtherType.
     - If EtherType != 0x0800 (not IPv4) or frame is too short, skip to next packet.
   - IPv4 Layer (starts at byte offset 14):
     - Increment IPv4 counter; compute IP header length = (lower nibble of first
       byte) * 4 bytes; read protocol number at IP offset 9.
     - Print Source IP (IP offsets 12..15), Destination IP (16..19), and Protocol.
   - Transport Layer (starts right after the IPv4 header):
     - If protocol == 6 (TCP) and enough bytes exist: increment TCP counter and
       print 2-byte Source Port and Destination Port.
     - Else if protocol == 17 (UDP): increment UDP counter and print Source Port,
       Destination Port, and UDP Length.
5. After reaching EOF, print the summary totals for Ethernet, IPv4, TCP, and UDP.

================================================================================
EXPLANATION
================================================================================
This program reads a binary `.pcap` file exported from Wireshark and manually
decodes the four protocol layers—Ethernet II, IPv4, TCP, and UDP—by walking byte
offsets inside each captured frame.

1. Binary `.pcap` File Layout & Endianness:
   Standard `.pcap` files (save as `Wireshark/tcpdump/... - pcap`, NOT `.pcapng`)
   begin with a 24-byte global header (`in.read(hdr, 24)`), followed by a series
   of `[16-byte record header][raw Ethernet frame]` pairs. Inside each 16-byte
   `pktHdr`, bytes `8..11` store the captured frame length in little-endian order,
   so `pktHdr[8] + pktHdr[9]*256 + pktHdr[10]*65536` reconstructs `len`. By
   contrast, network protocol headers inside `data[]` are big-endian, which is
   why `to16(a, b)` computes `a * 256 + b`.

2. Layer 2 — Ethernet II (`data[0..13]`):
   The first 6 bytes (`data + 0`) are Destination MAC, the next 6 (`data + 6`)
   are Source MAC—printed in hex by `printMAC()`, which resets `cout` back to
   `dec` afterwards—and `to16(data[12], data[13])` gives the EtherType. Only
   `0x0800` (IPv4) frames continue to Layer 3 (skipping ARP `0x0806` or IPv6).

3. Layer 3 — IPv4 (`ip = data + 14`):
   The lower 4 bits of `ip[0]` (`ip[0] % 16`) store the Internet Header Length
   (IHL) in 32-bit words, so multiplying by `4` yields `ihl` in bytes (20 bytes
   normally, or larger if IP options are present). `ip[9]` indicates the nested
   transport protocol (`6` for TCP, `17` for UDP), while `ip + 12` and `ip + 16`
   hold the 4-byte Source and Destination IPv4 addresses printed by `printIP()`.

4. Layer 4 — TCP / UDP (`l4 = ip + ihl`):
   Using `14 + ihl` handles variable-length IPv4 headers cleanly. Both TCP and
   UDP place 16-bit Source Port at `l4[0..1]` and Destination Port at `l4[2..3]`;
   UDP also stores its total datagram length (8-byte header + payload) at
   `l4[4..5]`. Finally, the summary prints how many frames matched each layer.
================================================================================
*/
