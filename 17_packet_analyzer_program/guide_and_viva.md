# Experiment 17: Packet Analyzer Program

[Java](#2-how-to-perform-the-practical) · [C++](#c-implementation) · [Pseudocode](#pseudocode)

**Contents**
1. Aim
2. How to perform the practical
3. Important points / likely questions for this practical
4. The idea in plain English
5. Theory you need
6. Solution (HexAnalyzer.java, PacketAnalyzer.java)
7. How to run (real output)
8. Doing it in the exam (skeleton, common mistakes)
9. Viva questions

---

## 1. Aim

Write a program to analyze following packet formats captured through Wireshark for wired Network.
1. Ethernet 2. IP 3. TCP 4. UDP

---

## 2. How to perform the practical

| Files | Tools |
|---|---|
| `HexAnalyzer.java` (recommended, code in section 6a), `PacketAnalyzer.java` (full version, section 6b) | Java (javac/java), a terminal, Wireshark, a text editor (Notepad on Windows, TextEdit on Mac) to hold copied hex |

The lab PCs are **Windows**, so every step below is for **Windows Command Prompt** first. "On Mac:" lines are only for the fallback (your own laptop).

**Recommended exam path:** capture in Wireshark, copy ONE packet as a hex stream, paste it into HexAnalyzer, and show that every field it prints matches Wireshark's middle pane. Do it for one TCP packet and one UDP packet. PacketAnalyzer (reads a whole saved capture file) is the backup if the examiner asks for "the whole file".

### Step 0: Check Java

Open **Command Prompt** (Start menu, type `cmd`, Enter):
```
java -version
javac -version
```
Both should print a version. If `javac` is "not recognized", see the table at the end of this section. Both programs work on **Java 8 and newer** (they only use `Scanner`, `String.format`, `Files.readAllBytes`, `Paths.get` and `ByteBuffer`, all available in Java 8).

On Mac: same two commands in Terminal.

### Step 1: Make a folder and note your own IP / MAC

```
mkdir analyzer
cd analyzer
ipconfig /all
```
In the `ipconfig /all` output, find the **Ethernet adapter** block (or **Wireless LAN adapter Wi-Fi** if the PC is on Wi-Fi) and note:
- **Physical Address**, e.g. `A4-BB-6D-12-34-56`: this is your MAC. Our program prints it as `a4:bb:6d:12:34:56` (same bytes, lower case, colons).
- **IPv4 Address**, e.g. `192.168.1.10`: your IP.

These help you point at "this is my PC" in the output. Tip: `cls` clears the screen.

On Mac: same `mkdir` / `cd`, then `ifconfig en0` (look at `ether` for the MAC and `inet` for the IP).

### Step 2: Create `HexAnalyzer.java` and compile

1. On Windows: open **Notepad**, type in the HexAnalyzer code from section 6a, then File > Save As, go to the `analyzer` folder, set **"Save as type: All files"** and name it **`HexAnalyzer.java`** (otherwise Notepad saves `HexAnalyzer.java.txt`). The name must match `public class HexAnalyzer`.
   On Mac: `nano HexAnalyzer.java` or VS Code.
2. Compile:
   ```
   javac HexAnalyzer.java
   ```
   No output means success. `dir` (Mac: `ls`) should now show `HexAnalyzer.class`.

### Step 3: Capture in Wireshark (on Wi-Fi or Ethernet, NOT loopback)

1. Open **Wireshark** from the Start menu.
2. The start page lists interfaces with small moving graphs. Double-click the **real network interface** that has a moving graph:
   - **Windows lab PC:** **Ethernet** (the aim says wired network). If the PC is on wireless, **Wi-Fi**. Names may look like "Ethernet", "Ethernet 2", "Wi-Fi".
   - **Not** "Adapter for loopback traffic capture", and not VirtualBox / VMware adapters. Loopback packets have no Ethernet header, so all the offsets in the program would be wrong.
   - On Mac: **Wi-Fi: en0** (not `lo0`).
3. Make some traffic. In a **second** Command Prompt window:
   ```
   ipconfig /flushdns
   nslookup google.com
   curl http://example.com
   ```
   `ipconfig /flushdns` empties the DNS cache so a fresh DNS query really goes out. `curl` is built into Windows 10/11; if it is missing, just open `http://example.com` in the browser.
   On Mac: `sudo dscacheutil -flushcache`, then the same `nslookup` and `curl` commands.
4. Click the red **Stop** square.

### Sample inputs (which packet to copy, what to paste)

| Packet to pick | Display filter | What you paste into HexAnalyzer | What the program should print |
|---|---|---|---|
| A **TCP** packet, best the first SYN of the example.com connection | `tcp.flags.syn == 1 && tcp.flags.ack == 0` (or just `tcp`) | its hex stream, one long line like `001122334455aabbccddeeff0800450000400000...` | Ethernet (type `0x0800`), IPv4 (protocol `6 (TCP)`), TCP (ports, seq, ack, flags `SYN`, window) |
| A **UDP** packet, best a DNS query | `dns` (or `udp`) | its hex stream, like `001122334455aabbccddeeff080045000039...` | Ethernet, IPv4 (protocol `17 (UDP)`), UDP (dst port `53`, length, checksum) |

The hex must start with the **destination MAC** (12 hex characters). If it starts with `02000000` or `1e000000` you captured on loopback. Capture again on Wi-Fi/Ethernet.

### Step 4: Copy a TCP packet as a hex stream

1. Filter `tcp.flags.syn == 1 && tcp.flags.ack == 0` and click the SYN packet in the top pane.
2. Right-click it → **Copy** → **...as a Hex Stream**. This works the same on Windows and Mac.
3. Paste it into Notepad (Mac: TextEdit) so you don't lose it.

(Use **...as a Hex Stream**, not "as Hex Dump". The stream is one line with no spaces or offsets.)

### Step 5: Run HexAnalyzer and paste

```
java HexAnalyzer
```
It prints `Paste the hex stream of one Ethernet frame:`. Paste the line and press Enter. In Windows Command Prompt, paste with **right-click** or **Ctrl+V** (Mac: Cmd+V). Example output (SYN packet; MACs and local IP here are example values, yours will differ):
```
--- Ethernet ---
Destination MAC : 00:11:22:33:44:55
Source MAC      : aa:bb:cc:dd:ee:ff
EtherType       : 0x0800

--- IPv4 ---
Version         : 4
Header length   : 20 bytes
Total length    : 64
TTL             : 64
Protocol        : 6 (TCP)
Source IP       : 192.168.1.10
Destination IP  : 104.20.23.154

--- TCP ---
Source port     : 57822
Destination port: 80
Sequence no.    : 4004683588
Ack no.         : 0
Header length   : 44 bytes
Flags           : SYN 
Window size     : 65535
```
This example was captured on a Mac. On a **Windows** PC your outgoing packets usually show **TTL 128** (Windows starts at 128, Mac and Linux at 64), and the SYN's TCP header is often **32 bytes** instead of 44 (Windows sends fewer TCP options). Both are normal.

### Step 6: Compare with Wireshark's middle pane

In Wireshark, with the same packet selected, expand **Ethernet II**, **Internet Protocol Version 4** and **Transmission Control Protocol** in the middle pane, and check line by line:

| Program prints | Wireshark middle pane shows |
|---|---|
| Destination MAC / Source MAC | Ethernet II → Destination / Source |
| EtherType 0x0800 | Ethernet II → Type: IPv4 (0x0800) |
| Version, Header length | IPv4 → Version: 4, Header Length: 20 bytes (5) |
| Total length, TTL | IPv4 → Total Length, Time to Live |
| Protocol 6 (TCP) | IPv4 → Protocol: TCP (6) |
| Source IP / Destination IP | IPv4 → Source Address / Destination Address |
| Source port / Destination port | TCP → Source Port / Destination Port |
| Sequence no. / Ack no. | TCP → **Sequence Number (raw)** / Acknowledgment number (raw). The plain "Sequence Number: 0" is Wireshark's relative number. |
| Header length 44 bytes | TCP → Header Length: 44 bytes (11) |
| Flags SYN | TCP → Flags (Wireshark may also show ECE, CWR; our program only checks the six main flags) |
| Window size | TCP → Window |

- **📸 Screenshot the terminal output and the Wireshark window side by side** (middle pane expanded for the same packet).

### Step 7: Repeat with a UDP packet (DNS)

1. Filter `dns`, click a **Standard query** packet.
2. Right-click → **Copy** → **...as a Hex Stream**.
3. Run `java HexAnalyzer` again and paste. Example output:
   ```
   --- Ethernet ---
   Destination MAC : 00:11:22:33:44:55
   Source MAC      : aa:bb:cc:dd:ee:ff
   EtherType       : 0x0800

   --- IPv4 ---
   Version         : 4
   Header length   : 20 bytes
   Total length    : 57
   TTL             : 64
   Protocol        : 17 (UDP)
   Source IP       : 192.168.1.10
   Destination IP  : 192.168.1.1

   --- UDP ---
   Source port     : 49921
   Destination port: 53
   Length          : 37
   Checksum        : 0xeada
   ```
4. Compare with Wireshark's **User Datagram Protocol** section: Source Port, Destination Port 53, Length, Checksum.
- **📸 Screenshot terminal and Wireshark side by side** again.

### Step 8 (if asked): PacketAnalyzer on a whole capture file

1. Type in `PacketAnalyzer.java` (section 6b) in Notepad, save as `PacketAnalyzer.java` (Save as type: All files) and compile: `javac PacketAnalyzer.java`.
2. In Wireshark: **File → Save As**. On Windows, browse to your `analyzer` folder (for example `C:\Users\<you>\analyzer`; type `cd` alone in Command Prompt to print the current folder). In the "Save as" format dropdown pick **Wireshark/tcpdump/... - pcap** (NOT pcapng, which is the default). Save your own capture as **`capture.pcap`** in the same folder as the program.
   - Tip: to keep the file small, first filter `dns || tcp.port == 80`, then in Save As choose "All packets: **Displayed**".
3. Run:
   ```
   java PacketAnalyzer
   ```
   Type `capture.pcap` at `Enter pcap file name:`. It prints one block per packet:
   ```
   ========== Packet 2 (71 bytes) ==========
   Ethernet : dst 00:11:22:33:44:55  src aa:bb:cc:dd:ee:ff  type 0x0800
   IPv4     : version 4  header 20 bytes  total length 57  TTL 64  protocol 17
              192.168.1.10 -> 192.168.1.1
   UDP      : port 49921 -> 53  length 37  checksum 0xeada
   ...
   Total packets: 14
   ```
   IPv6 packets print `Not IPv4, skipped.`, which is expected.
- **📸 Screenshot** the output, especially a SYN, SYN-ACK, ACK sequence.

### What to say to the examiner

> "Wireshark saves each packet as raw bytes. My program reads those bytes and decodes them the same way Wireshark's middle pane does. The first 14 bytes are the Ethernet header: destination MAC, source MAC and type 0x0800, which means IPv4 is next. In the IPv4 header I read version and IHL from the first byte, then TTL, protocol, and the source and destination IPs. Protocol 6 means TCP and 17 means UDP. The TCP or UDP header starts after 14 plus IHL times 4 bytes. For TCP I print ports, sequence and ack numbers, header length, flags and window; for UDP, ports, length and checksum. As you can see, every value matches Wireshark for the same packet."

### If something goes wrong

| Problem | Fix |
|---|---|
| Windows: `'javac' is not recognized as an internal or external command` | The JDK is not on PATH. Use the full path, e.g. `"C:\Program Files\Java\jdk-17\bin\javac" HexAnalyzer.java` and `"C:\Program Files\Java\jdk-17\bin\java" HexAnalyzer` (check the real folder name in `C:\Program Files\Java\`). Or ask the lab assistant. |
| Windows: `javac: file not found: HexAnalyzer.java` | Notepad added `.txt`. Check with `dir`. Save again with "Save as type: All files", or `ren HexAnalyzer.java.txt HexAnalyzer.java`. |
| `class HexAnalyzer is public, should be declared in a file named HexAnalyzer.java` | Class name and file name must match exactly, including capitals. |
| Lab PC has **Java 8** | No change needed. Both programs avoid newer APIs (`Files.readAllBytes` and `Paths.get` are Java 7). If you write your own version, don't use `Path.of(...)` (Java 11; use `Paths.get(...)`), `Files.readString` (Java 11; use `new String(Files.readAllBytes(Paths.get(f)))`), `"x".repeat(n)` (Java 11; use a loop) or `var` (Java 10; write the real type). |
| Wireshark shows **no interfaces** (Windows) | Close Wireshark and open it again with right-click > **Run as administrator**. If still empty, **Npcap** (the capture driver) is not installed; ask the lab assistant. |
| Pasting into Command Prompt does nothing | Right-click inside the window to paste. Very old Windows: click the window icon (top-left) > Edit > Paste. |
| Values look random, EtherType not 0x0800 | You captured on loopback, or copied "as Hex Dump" instead of "as a Hex Stream". Capture on Wi-Fi/Ethernet and copy as a Hex Stream. |
| `EtherType : 0x86dd` then "Not IPv4" | That packet is IPv6. Pick another packet (filter `ip && tcp` or `ip && udp`). |
| IPs print as negative numbers like `-64.-88...` | Missing `& 0xFF` in `u8`. |
| Sequence number is negative | `u32` must return `long`, not `int`. |
| TCP fields wrong but IP fine | Transport start must be `14 + ihl`, and IHL is multiplied by 4. |
| `NumberFormatException` | The pasted text is not a clean hex stream (half copied, or Hex Dump). Copy again. |
| PacketAnalyzer: `Not a pcap file...` | You saved as pcapng. Save As again with format "Wireshark/tcpdump - pcap". |
| PacketAnalyzer: `Link type 0 is not Ethernet...` | Capture was on loopback. Capture on Wi-Fi/Ethernet. |
| `NoSuchFileException` | File name typo, or `capture.pcap` is not in the folder you run from. Check with `dir` (Mac: `ls`). Windows may hide the extension, so the file may really be `capture.pcap.pcap`; or type the full path like `C:\Users\<you>\Desktop\capture.pcap`. |

---

## 3. Important points / likely questions for this practical

- **What does the program do?** It **takes the raw bytes of one captured packet and decodes the Ethernet, IPv4 and TCP/UDP headers field by field**, the same way Wireshark's middle pane does. Then I show that every value matches Wireshark.
- **How does it know what comes next?** Each header has **one field that says what is inside it**. The Ethernet **type 0x0800 means "IPv4 is next"**, and the IPv4 **protocol field 6 means TCP, 17 means UDP**.
- **Header sizes?** **Ethernet 14 bytes, IPv4 20 bytes, TCP 20 bytes, UDP 8 bytes.** IPv4 and TCP can be longer when they carry extra options; for example a SYN packet's TCP header is often 32 or 44 bytes.
- **Why `& 0xFF`?** In Java a **byte is signed**, so it holds -128 to 127, and a byte like `0xc0` (192) would print as -64. **`& 0xFF` turns it back into 0 to 255**, which is what we want for IPs and ports.
- **Why `long` for sequence numbers?** The sequence number is **32 bits and never negative, so it can go up to about 4.29 billion**. Java's `int` only goes up to about 2.1 billion, so big values would come out negative. **`long` fits it**.
- **Why not capture on loopback?** Loopback is traffic from the PC to itself, so it **never goes on a real network and has no Ethernet header** (no MAC addresses). Then **every byte position in my program would be wrong**.
- **Why does Wireshark show Seq 0 but my program shows a big number?** Wireshark shows a **"relative" sequence number by default**, meaning it subtracts the starting number so the connection starts at 0. **My program prints the real (raw) number**, which matches Wireshark's "Sequence Number (raw)" line.
- **Why is there no FCS?** The FCS is the **error-check code (CRC) at the end of every Ethernet frame**. The **network card checks it and removes it** before Wireshark gets the frame, so it is not in the captured bytes.
- **Network byte order?** It means **big-endian: the most important byte is sent first**. So the two bytes `00 35` mean 0x0035 = 53, and in code a 2-byte field is `(b[i] << 8) | b[i+1]`.
- **pcap vs pcapng?** They are **two file formats for saving captures**. **PacketAnalyzer only reads the older, simpler pcap**, but Wireshark saves pcapng by default, so in Save As I must **pick "pcap"**.

---

## 4. The idea in plain English

When Wireshark captures a packet it is really just saving a row of raw bytes, exactly as they came off the cable. Wireshark's middle pane looks clever, but all it does is walk along those bytes and say "the first 6 are the destination MAC, the next 6 are the source MAC, the next 2 are the type..." and so on. Our program does the same walk, by hand.

Think of a frame as a set of envelopes, one inside the other. Ethernet is the outer envelope, IP is inside it, TCP or UDP is inside that, and the real data (HTTP, DNS) is in the middle.

```
 byte 0                 14                   34                      54 (or 42 for UDP)
   |  Ethernet (14 B)    |   IPv4 (20 B)      |  TCP (20+ B) / UDP (8 B) |  data ...
   +--------------------+--------------------+--------------------------+-----------
   | dst MAC | src MAC  | ver/IHL ... src IP | src port | dst port ...  | GET / HTTP
   | 6       | 6   |type| ... dst IP         |                          |
   +--------------------+--------------------+--------------------------+-----------
                    ^                      ^
          type 0x0800 = "IPv4 inside"   protocol 6 = "TCP inside", 17 = "UDP inside"
```

Each header has one field that tells you what comes next. That is the whole trick:

```
Ethernet type field ──0x0800──> read IPv4 header
IPv4 protocol field ──6───────> read TCP header
                    └─17──────> read UDP header
IPv4 IHL field tells you how long the IP header is, so you know where TCP/UDP starts.
```

A real example: a DNS query a laptop sent to its router, copied out of Wireshark as one hex string (MACs and local IPs replaced with example values):

```
001122334455 aabbccddeeff 0800 | 45 00 0039 3266 0000 40 11 c4f2 c0a8010a c0a80101 | c301 0035 0025 eada | fec8...
 dst MAC      src MAC     type |  IPv4: ver=4,IHL=5 ... TTL=64 proto=17 src IP  dst IP | UDP: 49921 -> 53 len 37 | DNS
```

`c0a8010a` is `c0.a8.01.0a` = `192.168.1.10`. `0035` is 53, the DNS port. Once you see that, the program is just "read 2 bytes here, read 4 bytes there".

There are two ways to feed bytes to the program:

1. **HexAnalyzer.java (recommended for the exam).** In Wireshark, right-click one packet, Copy, "...as a Hex Stream", paste it into the program. It decodes that one frame. About 100 lines, nothing to know about file formats.
2. **PacketAnalyzer.java (full version).** Save the whole capture as a `.pcap` file and the program loops through every packet in it. Same decoding, plus reading the pcap file layout.

**Why the hex one is primary:** the decoding part (the part the aim is actually about: Ethernet, IP, TCP, UDP) is identical in both. The pcap version adds a file header, per-packet record headers and a byte-order (endianness) check, which is extra stuff to remember and extra places to make a typo under exam pressure. With the hex version, if something goes wrong, you can compare your output directly with Wireshark's middle pane for that single packet. If the examiner says "read the whole file", you then show PacketAnalyzer, which reuses the same helpers.

---

## 5. Theory you need

### Unsigned bytes in Java

Java's `byte` is signed (-128 to 127). Byte `0xc0` (192) would print as -64. So we always do `b[i] & 0xFF` to get 0..255. Multi-byte fields in network headers are **big-endian** (most significant byte first), so a 2-byte field is `(b[i] << 8) | b[i+1]`.

### Ethernet II header (14 bytes captured)

```
+-------------------+-------------------+-----------+---------------------+---------+
| Destination MAC 6 | Source MAC 6      | Type 2    | Payload 46-1500     | FCS 4   |
+-------------------+-------------------+-----------+---------------------+---------+
 offset 0            offset 6            offset 12   offset 14
```
Type: 0x0800 IPv4, 0x0806 ARP, 0x86DD IPv6. The FCS (CRC) is checked and removed by the network card, so it is normally NOT in the captured bytes.

### IPv4 header (20 bytes without options), offsets from start of IP

```
 0      4      8              16     19              31   (bits)
+------+------+---------------+---------------------------+
|Ver 4 |IHL 4 | DSCP/ECN 8    | Total Length 16           |  bytes 0-3
+------+------+---------------+------+--------------------+
| Identification 16           |Flg 3 | Fragment Offset 13 |  bytes 4-7
+-------------+---------------+------+--------------------+
| TTL 8       | Protocol 8    | Header Checksum 16        |  bytes 8-11
+-------------+---------------+---------------------------+
| Source IP Address 32                                    |  bytes 12-15
+---------------------------------------------------------+
| Destination IP Address 32                               |  bytes 16-19
+---------------------------------------------------------+
```
Version = high 4 bits of byte 0, IHL = low 4 bits (in 32-bit words, so x4 for bytes; 5 means 20 bytes). Protocol: 1 ICMP, 6 TCP, 17 UDP.

### TCP header (20 bytes without options)

```
+---------------------------+---------------------------+
| Source Port 16            | Destination Port 16       |  bytes 0-3
+---------------------------+---------------------------+
| Sequence Number 32                                    |  bytes 4-7
+-------------------------------------------------------+
| Acknowledgement Number 32                             |  bytes 8-11
+------+------+-------------+---------------------------+
|Off 4 |Rsv 4 | Flags 8     | Window Size 16            |  bytes 12-15
+------+------+-------------+---------------------------+
| Checksum 16               | Urgent Pointer 16         |  bytes 16-19
+---------------------------+---------------------------+
Flags byte (byte 13):  CWR ECE URG ACK PSH RST SYN FIN
                       0x80 0x40 0x20 0x10 0x08 0x04 0x02 0x01
```
Data offset = high 4 bits of byte 12, x4 = header length in bytes (SYN packets often show 40 or 44 because of options like MSS, window scale, timestamps).

### UDP header (8 bytes)

```
+---------------------------+---------------------------+
| Source Port 16            | Destination Port 16       |
+---------------------------+---------------------------+
| Length 16 (header+data)   | Checksum 16               |
+---------------------------+---------------------------+
```

### The pcap file (only for PacketAnalyzer)

```
+--------------------------+  24-byte global header
| magic(4) ver(2+2) ...    |  magic a1b2c3d4 (big-endian file) or d4c3b2a1 (little-endian file)
| snaplen(4) linktype(4)   |  linktype at offset 20: 1 = Ethernet, 0 = BSD loopback
+--------------------------+
| ts_sec ts_usec           |  16-byte record header per packet
| incl_len  orig_len       |  incl_len (offset 8) = bytes of the frame saved in file
+--------------------------+
| frame bytes (incl_len)   |  <- Ethernet header starts here
+--------------------------+
| next record header ...   |
```
Careful: the pcap headers are written in the **PC's** byte order (little-endian on Intel/ARM laptops), but the packet bytes inside are in **network** order (big-endian). That is why PacketAnalyzer uses a `ByteBuffer` switched to LITTLE_ENDIAN only for the pcap headers, and the `u16/u32` helpers for the packet.

**pcap vs pcapng:** Wireshark's default format is pcapng (newer, block-based, magic `0a0d0d0a`). Our program only reads classic pcap. To save as pcap: **File > Save As > "Save as" dropdown: "Wireshark/tcpdump/... - pcap"**, file name `capture.pcap`. Or from a terminal: `tshark -r capture.pcapng -F pcap -w capture.pcap`.

---

## Pseudocode

**HexAnalyzer**

```cpp
auto frame = hexToBytes(keepHexDigits(readLine()));
auto eth = readEthernet(frame, 0);
print(eth.destination, eth.source, eth.type);
if (eth.type != 0x0800) return;
int ipStart = 14;
auto ip = readIpv4(frame, ipStart);
print(ip.version, ip.ihl * 4, ip.totalLength, ip.ttl, ip.protocol, ip.source, ip.destination);
int transport = ipStart + ip.ihl * 4;
if (ip.protocol == 6) print(readTcp(frame, transport));
else if (ip.protocol == 17) print(readUdp(frame, transport));
else print("Unsupported transport protocol");
```

**PacketAnalyzer**

```cpp
auto file = readBinaryFile(readLine());
auto order = pcapByteOrder(readU32(file, 0, BIG_ENDIAN));
if (!order || readU32(file, 20, order) != ETHERNET) return;
int count = 0;
for (int pos = 24; pos + 16 <= file.size();) {
    int length = readU32(file, pos + 8, order), start = pos + 16;
    if (start + length > file.size()) return error("Truncated record");
    print(++count, length);
    decodeEthernetIpv4TcpUdp(file.slice(start, length));
    pos = start + length;
}
print(count);
```

## 6. Solution

### 6a. HexAnalyzer.java (primary, memorise this one)

```java
import java.util.Scanner;

public class HexAnalyzer {

    // read 1, 2 or 4 bytes as an unsigned number (network order = big-endian)
    static int u8(byte[] b, int i) {
        return b[i] & 0xFF;
    }

    static int u16(byte[] b, int i) {
        return (u8(b, i) << 8) | u8(b, i + 1);
    }

    static long u32(byte[] b, int i) {
        return ((long) u16(b, i) << 16) | u16(b, i + 2);
    }

    // 6 bytes -> aa:bb:cc:dd:ee:ff
    static String mac(byte[] b, int i) {
        String s = "";
        for (int k = 0; k < 6; k++) {
            s += String.format("%02x", u8(b, i + k));
            if (k < 5) s += ":";
        }
        return s;
    }

    // 4 bytes -> 192.168.1.1
    static String ip(byte[] b, int i) {
        return u8(b, i) + "." + u8(b, i + 1) + "." + u8(b, i + 2) + "." + u8(b, i + 3);
    }

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);
        System.out.println("Paste the hex stream of one Ethernet frame:");
        String hex = sc.nextLine().replaceAll("[^0-9a-fA-F]", "");  // drop spaces/colons

        // hex text -> bytes (2 hex chars = 1 byte)
        byte[] b = new byte[hex.length() / 2];
        for (int i = 0; i < b.length; i++) {
            b[i] = (byte) Integer.parseInt(hex.substring(2 * i, 2 * i + 2), 16);
        }

        // 1. Ethernet header: 14 bytes
        System.out.println("\n--- Ethernet ---");
        System.out.println("Destination MAC : " + mac(b, 0));
        System.out.println("Source MAC      : " + mac(b, 6));
        int type = u16(b, 12);
        System.out.println("EtherType       : 0x" + String.format("%04x", type));

        if (type != 0x0800) {
            System.out.println("Not IPv4, stopping here.");
            return;
        }

        // 2. IPv4 header: starts at byte 14
        int p = 14;
        int ihl = (u8(b, p) & 0x0F) * 4;          // header length in bytes
        int proto = u8(b, p + 9);
        System.out.println("\n--- IPv4 ---");
        System.out.println("Version         : " + (u8(b, p) >> 4));
        System.out.println("Header length   : " + ihl + " bytes");
        System.out.println("Total length    : " + u16(b, p + 2));
        System.out.println("TTL             : " + u8(b, p + 8));
        System.out.println("Protocol        : " + proto + (proto == 6 ? " (TCP)" : proto == 17 ? " (UDP)" : ""));
        System.out.println("Source IP       : " + ip(b, p + 12));
        System.out.println("Destination IP  : " + ip(b, p + 16));

        // 3. Transport header: starts right after the IP header
        int t = p + ihl;

        if (proto == 6) {
            int flags = u8(b, t + 13);
            String f = "";
            if ((flags & 0x20) != 0) f += "URG ";
            if ((flags & 0x10) != 0) f += "ACK ";
            if ((flags & 0x08) != 0) f += "PSH ";
            if ((flags & 0x04) != 0) f += "RST ";
            if ((flags & 0x02) != 0) f += "SYN ";
            if ((flags & 0x01) != 0) f += "FIN ";

            System.out.println("\n--- TCP ---");
            System.out.println("Source port     : " + u16(b, t));
            System.out.println("Destination port: " + u16(b, t + 2));
            System.out.println("Sequence no.    : " + u32(b, t + 4));
            System.out.println("Ack no.         : " + u32(b, t + 8));
            System.out.println("Header length   : " + (u8(b, t + 12) >> 4) * 4 + " bytes");
            System.out.println("Flags           : " + f);
            System.out.println("Window size     : " + u16(b, t + 14));
        }
        else if (proto == 17) {
            System.out.println("\n--- UDP ---");
            System.out.println("Source port     : " + u16(b, t));
            System.out.println("Destination port: " + u16(b, t + 2));
            System.out.println("Length          : " + u16(b, t + 4));
            System.out.println("Checksum        : 0x" + String.format("%04x", u16(b, t + 6)));
        }
        else {
            System.out.println("Not TCP/UDP.");
        }

        sc.close();
    }
}
```

**Walkthrough**

- **Helpers `u8 / u16 / u32`.** Everything in the program is "read N bytes at offset i". `& 0xFF` fixes Java's signed byte. `u16` glues two bytes big-endian. `u32` returns a `long` because a sequence number like 4004683588 is bigger than Java's `int` max (about 2.1 billion).
- **`mac` and `ip`.** Pure formatting: MAC is 6 bytes in hex with colons, IP is 4 bytes in decimal with dots.
- **Hex to bytes.** `replaceAll("[^0-9a-fA-F]", "")` throws away spaces or colons, so it accepts both `001122...` and `00 11 22 ...`. Then every 2 hex characters become one byte with `Integer.parseInt(.., 16)`.
- **Ethernet.** Offsets 0, 6, 12 straight from the diagram. If the type is not 0x0800 we stop (ARP, IPv6 are out of scope).
- **IPv4.** IP starts at 14. Byte 0 holds two 4-bit fields: `>> 4` gives version, `& 0x0F` gives IHL. TTL is byte 8, protocol is byte 9, addresses at 12 and 16.
- **Transport.** It starts at `14 + IHL`, never hard-code 34, because IP options can make the header longer. Protocol 6 means TCP: ports, seq, ack, header length (`>> 4` then x4), flags by masking each bit, window. Protocol 17 means UDP: just four 2-byte fields.

### 6b. PacketAnalyzer.java (full version: reads a whole .pcap file)

Same helpers (`u8, u16, u32, mac, ip`) as above, so only the new parts are shown here. The complete file is `PacketAnalyzer.java` in this folder.

```java
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.file.Files;
import java.nio.file.Paths;
import java.util.Scanner;

public class PacketAnalyzer {

    // ... u8, u16, u32, mac, ip exactly as in HexAnalyzer ...

    public static void main(String[] args) throws Exception {

        Scanner sc = new Scanner(System.in);
        System.out.print("Enter pcap file name: ");
        String fileName = sc.nextLine().trim();

        byte[] b = Files.readAllBytes(Paths.get(fileName));
        ByteBuffer buf = ByteBuffer.wrap(b);

        // 1. pcap global header (24 bytes). The magic number tells the byte order.
        int magic = buf.getInt();
        if (magic == 0xd4c3b2a1) {
            buf.order(ByteOrder.LITTLE_ENDIAN);     // written by an Intel/ARM PC (usual case)
        }
        else if (magic != 0xa1b2c3d4) {
            System.out.println("Not a pcap file. Save it as 'Wireshark/tcpdump - pcap', not pcapng.");
            return;
        }

        int linkType = buf.getInt(20);
        if (linkType != 1) {
            System.out.println("Link type " + linkType + " is not Ethernet. Capture on Wi-Fi/Ethernet, not loopback.");
            return;
        }

        // 2. Packets: each one = 16-byte record header + the frame bytes
        int pos = 24;
        int count = 0;

        while (pos + 16 <= b.length) {

            int capLen = buf.getInt(pos + 8);       // bytes of this frame saved in file
            int p = pos + 16;                       // frame starts here
            count++;

            System.out.println("\n========== Packet " + count + " (" + capLen + " bytes) ==========");
            analyze(b, p);

            pos = p + capLen;                       // jump to next packet
        }

        System.out.println("\nTotal packets: " + count);
        sc.close();
    }

    static void analyze(byte[] b, int p) {

        // Ethernet header: 14 bytes
        int type = u16(b, p + 12);
        System.out.println("Ethernet : dst " + mac(b, p) + "  src " + mac(b, p + 6)
                + "  type 0x" + String.format("%04x", type));

        if (type != 0x0800) {
            System.out.println("Not IPv4, skipped.");
            return;
        }

        // IPv4 header: starts after the 14-byte Ethernet header
        int ipStart = p + 14;
        int ihl = (u8(b, ipStart) & 0x0F) * 4;
        int proto = u8(b, ipStart + 9);
        System.out.println("IPv4     : version " + (u8(b, ipStart) >> 4)
                + "  header " + ihl + " bytes"
                + "  total length " + u16(b, ipStart + 2)
                + "  TTL " + u8(b, ipStart + 8)
                + "  protocol " + proto);
        System.out.println("           " + ip(b, ipStart + 12) + " -> " + ip(b, ipStart + 16));

        // Transport header: starts after the IP header
        int t = ipStart + ihl;

        if (proto == 6) {
            // ... same flag-string code as HexAnalyzer ...
            System.out.println("TCP      : port " + u16(b, t) + " -> " + u16(b, t + 2)
                    + "  seq " + u32(b, t + 4)
                    + "  ack " + u32(b, t + 8));
            System.out.println("           flags [" + f.trim() + "]  window " + u16(b, t + 14)
                    + "  header " + (u8(b, t + 12) >> 4) * 4 + " bytes");
        }
        else if (proto == 17) {
            System.out.println("UDP      : port " + u16(b, t) + " -> " + u16(b, t + 2)
                    + "  length " + u16(b, t + 4)
                    + "  checksum 0x" + String.format("%04x", u16(b, t + 6)));
        }
        else {
            System.out.println("Not TCP/UDP, skipped.");
        }
    }
}
```

**Walkthrough of the new parts**

- **Read the whole file** with `Files.readAllBytes`. A small capture is a few KB, so no streams needed.
- **Magic number.** `ByteBuffer` reads big-endian by default. If the first 4 bytes read as `0xd4c3b2a1`, the file was written little-endian, so we flip the buffer to LITTLE_ENDIAN for the rest of the pcap headers. If it is neither, it is probably a pcapng file and we tell the user how to fix it.
- **Link type** (offset 20) must be 1 (Ethernet). A loopback capture on macOS gives 0 (NULL/Loopback: a 4-byte "address family" header, no MACs), so we refuse it.
- **Loop over packets.** Each record header is 16 bytes; at offset 8 inside it is `incl_len`, the number of frame bytes that follow. We decode the frame at `pos + 16`, then jump to `pos + 16 + incl_len` for the next one.
- **`analyze`** is the same Ethernet > IPv4 > TCP/UDP walk as the hex version, just printed more compactly, one packet per block.

### Your own capture file (for PacketAnalyzer)

PacketAnalyzer needs a capture file to read. Make your own: capture on Wi-Fi/Ethernet while you run `nslookup example.com` and open `http://example.com`, stop, then **File > Save As**, format **"Wireshark/tcpdump/... - pcap"**, name **`capture.pcap`**. A good small capture has:
- a DNS query/response over UDP port 53,
- a complete HTTP connection on TCP port 80 (3-way handshake, GET, 200 OK, FIN/ACK close),
- maybe some IPv6 packets (type 0x86dd, the program skips them on purpose).

Keep a copy of it on your laptop/pen drive in case live capture does not work in the lab.

---

## 7. How to run

```
cd lab-exam\2-standalone-programs\17-packet-analyzer-program
javac HexAnalyzer.java PacketAnalyzer.java
java HexAnalyzer
java PacketAnalyzer
```
At the PacketAnalyzer prompt type `capture.pcap` (your own capture, saved as pcap). On Mac use `/` instead of `\` in the path. (Delete the `.class` files afterwards if you want a clean folder: `del *.class` on Windows, `rm *.class` on Mac.)

**Getting the hex stream in Wireshark:** select a packet in the top pane, right-click > **Copy > ...as a Hex Stream** (you can also right-click the "Frame ..." line in the middle pane and choose the same). Paste it after the prompt.

**Real output: HexAnalyzer, UDP (a DNS query packet)**

(MAC addresses and local IPs in all outputs below are replaced with example values. Your own values will differ.)

```
Paste the hex stream of one Ethernet frame:
001122334455aabbccddeeff080045000039326600004011c4f2c0a8010ac0a80101c30100350025eadafec801000001000000000000076578616d706c6503636f6d0000010001

--- Ethernet ---
Destination MAC : 00:11:22:33:44:55
Source MAC      : aa:bb:cc:dd:ee:ff
EtherType       : 0x0800

--- IPv4 ---
Version         : 4
Header length   : 20 bytes
Total length    : 57
TTL             : 64
Protocol        : 17 (UDP)
Source IP       : 192.168.1.10
Destination IP  : 192.168.1.1

--- UDP ---
Source port     : 49921
Destination port: 53
Length          : 37
Checksum        : 0xeada
```

**Real output: HexAnalyzer, TCP (the SYN packet of an HTTP connection to example.com)**

```
Paste the hex stream of one Ethernet frame:
001122334455aabbccddeeff0800450000400000000040063958c0a8010a6814179ae1de0050eeb29f4400000000b0c2ffff43110000020405b4010303060101080a2d4114630000000004020000

--- Ethernet ---
Destination MAC : 00:11:22:33:44:55
Source MAC      : aa:bb:cc:dd:ee:ff
EtherType       : 0x0800

--- IPv4 ---
Version         : 4
Header length   : 20 bytes
Total length    : 64
TTL             : 64
Protocol        : 6 (TCP)
Source IP       : 192.168.1.10
Destination IP  : 104.20.23.154

--- TCP ---
Source port     : 57822
Destination port: 80
Sequence no.    : 4004683588
Ack no.         : 0
Header length   : 44 bytes
Flags           : SYN 
Window size     : 65535
```
Wireshark shows this same packet as `Flags: 0x0c2 (SYN, ECE, CWR)` and `Sequence Number (raw): 4004683588`. Our program prints only SYN because we did not check the two ECN bits (0x80 CWR, 0x40 ECE); add two more `if` lines if the examiner asks. Wireshark's "Sequence Number: 0" is a *relative* number; the raw one matches ours.

**Real output: PacketAnalyzer on a saved 14-packet capture, `capture.pcap` (first 7 packets and packet 12 shown)**

```
Enter pcap file name: capture.pcap

========== Packet 1 (91 bytes) ==========
Ethernet : dst 00:11:22:33:44:55  src aa:bb:cc:dd:ee:ff  type 0x86dd
Not IPv4, skipped.

========== Packet 2 (71 bytes) ==========
Ethernet : dst 00:11:22:33:44:55  src aa:bb:cc:dd:ee:ff  type 0x0800
IPv4     : version 4  header 20 bytes  total length 57  TTL 64  protocol 17
           192.168.1.10 -> 192.168.1.1
UDP      : port 49921 -> 53  length 37  checksum 0xeada

========== Packet 3 (103 bytes) ==========
Ethernet : dst aa:bb:cc:dd:ee:ff  src 00:11:22:33:44:55  type 0x0800
IPv4     : version 4  header 20 bytes  total length 89  TTL 63  protocol 17
           192.168.1.1 -> 192.168.1.10
UDP      : port 53 -> 49921  length 69  checksum 0x0dd8

========== Packet 4 (78 bytes) ==========
Ethernet : dst 00:11:22:33:44:55  src aa:bb:cc:dd:ee:ff  type 0x0800
IPv4     : version 4  header 20 bytes  total length 64  TTL 64  protocol 6
           192.168.1.10 -> 104.20.23.154
TCP      : port 57822 -> 80  seq 4004683588  ack 0
           flags [SYN]  window 65535  header 44 bytes

========== Packet 5 (74 bytes) ==========
Ethernet : dst aa:bb:cc:dd:ee:ff  src 00:11:22:33:44:55  type 0x0800
IPv4     : version 4  header 20 bytes  total length 60  TTL 59  protocol 6
           104.20.23.154 -> 192.168.1.10
TCP      : port 80 -> 57822  seq 2038827846  ack 4004683589
           flags [ACK SYN]  window 65535  header 40 bytes

========== Packet 6 (66 bytes) ==========
Ethernet : dst 00:11:22:33:44:55  src aa:bb:cc:dd:ee:ff  type 0x0800
IPv4     : version 4  header 20 bytes  total length 52  TTL 64  protocol 6
           192.168.1.10 -> 104.20.23.154
TCP      : port 57822 -> 80  seq 4004683589  ack 2038827847
           flags [ACK]  window 2061  header 32 bytes

========== Packet 7 (140 bytes) ==========
Ethernet : dst 00:11:22:33:44:55  src aa:bb:cc:dd:ee:ff  type 0x0800
IPv4     : version 4  header 20 bytes  total length 126  TTL 64  protocol 6
           192.168.1.10 -> 104.20.23.154
TCP      : port 57822 -> 80  seq 4004683589  ack 2038827847
           flags [ACK PSH]  window 2061  header 32 bytes
...
========== Packet 12 (66 bytes) ==========
Ethernet : dst 00:11:22:33:44:55  src aa:bb:cc:dd:ee:ff  type 0x0800
IPv4     : version 4  header 20 bytes  total length 52  TTL 64  protocol 6
           192.168.1.10 -> 104.20.23.154
TCP      : port 57822 -> 80  seq 4004683663  ack 2038828784
           flags [ACK FIN]  window 2048  header 32 bytes
...
Total packets: 14
```

Notice the story the output tells: SYN (seq 4004683588), SYN+ACK whose ack is 4004683589 (= our seq + 1), then ACK: that is the 3-way handshake. TTL 64 going out from the Mac, TTL 59 coming back from the server (it probably started at 64 and crossed 5 routers).

**Real error messages (tested):**

```
Enter pcap file name: s.pcapng
Not a pcap file. Save it as 'Wireshark/tcpdump - pcap', not pcapng.

Enter pcap file name: lo.pcap
Link type 0 is not Ethernet. Capture on Wi-Fi/Ethernet, not loopback.
```

---

## 8. Doing it in the exam

**Skeleton to memorise** (write the comments first, then fill in):

```
helpers: u8 (& 0xFF), u16 (<<8 |), u32 (long), mac (6 x %02x), ip (4 x dots)
main:
    read line, strip non-hex, every 2 chars -> byte
    Ethernet: mac(0), mac(6), type = u16(12); if != 0x0800 stop
    IP at p = 14: ver = u8>>4, ihl = (u8&0x0F)*4, totLen u16(p+2), ttl u8(p+8),
                  proto u8(p+9), src ip(p+12), dst ip(p+16)
    t = p + ihl
    TCP (6):  ports u16(t), u16(t+2), seq u32(t+4), ack u32(t+8),
              hdr (u8(t+12)>>4)*4, flags u8(t+13), window u16(t+14)
    UDP (17): ports u16(t), u16(t+2), len u16(t+4), checksum u16(t+6)
```

Offsets to remember: **0, 6, 12, 14** for Ethernet; **+2, +8, +9, +12, +16** in IP; **+4, +8, +12, +13, +14** in TCP; **+4, +6** in UDP.

**Common mistakes**

- Forgetting `& 0xFF`: IPs come out as `-64.-88.0.-120`.
- Using `int` for seq/ack: big numbers come out negative. Use `long`.
- Hard-coding the TCP start as 34 instead of `14 + ihl`.
- Forgetting IHL and TCP data offset are in 4-byte words (multiply by 4).
- Copying "as Hex Dump" (has offsets and ASCII columns) instead of "as a Hex Stream". The stream is one line with no spaces.
- Capturing on loopback: no Ethernet header, all offsets wrong.
- For PacketAnalyzer: saving as pcapng (Wireshark's default) instead of pcap.

---

## 9. Viva questions

1. **What does your program do?** It **takes the raw bytes of a captured packet and decodes the Ethernet, IPv4 and TCP/UDP headers field by field**, like Wireshark's middle pane. For example it reads bytes 0 to 5 as the destination MAC, 6 to 11 as the source MAC, and so on.
2. **How do you know what is inside the Ethernet frame?** From the **EtherType field at bytes 12 and 13** of the frame. **0x0800 means IPv4 is inside**, 0x0806 means ARP, and 0x86DD means IPv6.
3. **How do you know whether it is TCP or UDP?** From the **Protocol field in the IPv4 header** (byte 9 of the IP header). **6 means TCP, 17 means UDP**, and 1 means ICMP (ping).
4. **Why `& 0xFF`?** Java bytes are **signed**, so a byte like 192 would come out as -64. **`& 0xFF` keeps only the 8 bits and gives the correct value from 0 to 255.**
5. **What is network byte order?** It is **big-endian: the most important byte is sent first**. ("Endianness" just means which byte comes first.) For example port 53 is sent as `00 35`, not `35 00`. All header fields use this order.
6. **Why is the sequence number stored in a `long`?** It is a **32-bit number that is never negative, so it can go up to about 4.29 billion**. A Java `int` stops at about 2.1 billion and would show big values as negative, so I use **`long`**.
7. **What is IHL and why multiply by 4?** IHL is the **IP Header Length**. It is **counted in 4-byte blocks, not bytes**, so I multiply by 4. The normal value is **5, which means 5 × 4 = 20 bytes**; the maximum is 15, which means 60 bytes.
8. **Why is the TCP header 44 bytes in the SYN packet?** Because the **SYN packet carries extra options**, for example the **MSS (the biggest data size the sender can accept in one segment)**, window scaling and timestamps. The **data offset field** in the TCP header tells the real length, so my program reads it instead of assuming 20.
9. **Name the TCP flags.** The six main ones are **URG, ACK, PSH, RST, SYN, FIN**. **SYN starts a connection, FIN closes it politely, RST closes it suddenly, ACK confirms received data, PSH says "give this data to the app now"**, and URG marks urgent data. (There are also ECE and CWR, used for congestion signals.)
10. **Why doesn't the capture contain the FCS?** The FCS is the **CRC error check at the end of each Ethernet frame**. The **network card checks it and removes it** before giving the frame to the operating system, so Wireshark never sees it.
11. **What is the difference between pcap and pcapng?** Both are **file formats for saving captured packets**. **pcap is the old simple one**: a 24-byte file header, then a 16-byte header before each packet. **pcapng is Wireshark's newer default** and can also store comments and several interfaces. **My program reads only pcap.**
12. **What is the magic number for?** It is the **first 4 bytes of a pcap file**. It **proves the file is pcap** and also **tells which byte order the file headers were written in**: if I read it as `a1b2c3d4` the order is big-endian, if I read `d4c3b2a1` it is little-endian (the usual case on Intel PCs), so I switch the reading order.
13. **What is link type 1?** It is a number in the pcap file header that says **what kind of frames are inside. 1 means Ethernet.** A loopback capture has **link type 0**, which has a small 4-byte header instead of MAC addresses, so my program refuses it.
14. **Why is the UDP header only 8 bytes?** Because **UDP is connectionless and does no error recovery**, so it needs **no sequence numbers, ACKs, window or flags**. It only has **source port, destination port, length and checksum** (a checksum is a small number computed from the data, used to detect if it got corrupted).
15. **Why does TTL differ in the two directions (64 vs 59)?** TTL (**Time To Live**) **goes down by 1 at every router**. The server probably sent 64 and the packet **crossed 5 routers**, so it arrived as 59. My own outgoing packet was captured **before it left my PC**, so it still showed the starting value (64 on Mac, usually 128 on Windows).
16. **The source MAC looks random (in the example, aa:bb:...), not a real vendor address. Why?** Modern Windows, Mac and phones can use a **private, randomly made Wi-Fi MAC address** for privacy, instead of the real hardware one. You can tell because a **special bit in the first byte is set ("locally administered")**, and Wireshark labels it that way.
17. **The aim says wired; you captured on Wi-Fi?** It makes no difference to my program, because **in normal mode the Wi-Fi driver hands packets to the PC as normal Ethernet frames**. So the bytes and positions are exactly the same. On the lab PC I pick the **Ethernet** interface anyway.
18. **Why recommend the hex-stream version?** The **header decoding is exactly the same** in both programs, but the hex version **skips reading the pcap file format and its byte-order check**. So it is **shorter, has fewer places to make mistakes, and is easy to check against one packet in Wireshark**.

## C++ implementation

Use [`HexAnalyzer.cpp`](HexAnalyzer.cpp) and [`PacketAnalyzer.cpp`](PacketAnalyzer.cpp).

Open a terminal in this experiment folder. The examples use C++17.

### Compile

**Windows (MinGW-w64 g++)**

```powershell
g++ -std=c++17 HexAnalyzer.cpp -o HexAnalyzer.exe
g++ -std=c++17 PacketAnalyzer.cpp -o PacketAnalyzer.exe
```

**Linux (g++)**

```bash
g++ -std=c++17 HexAnalyzer.cpp -o HexAnalyzer.out
g++ -std=c++17 PacketAnalyzer.cpp -o PacketAnalyzer.out
```

### Run

| Program | Windows | Linux |
|---|---|---|
| HexAnalyzer | `.\HexAnalyzer.exe` | `./HexAnalyzer.out` |
| PacketAnalyzer | `.\PacketAnalyzer.exe` | `./PacketAnalyzer.out` |

Run `HexAnalyzer` and paste one Ethernet frame as hex, just as in the Java example. For a full capture, run `PacketAnalyzer` and enter the path to a classic Ethernet `.pcap` file.

### Walkthrough

Both programs read bytes as unsigned and use shifts to build big-endian header fields. `PacketAnalyzer` reads the pcap magic to select the byte order for file and record headers, then decodes Ethernet, IPv4, TCP and UDP fields in network order.

### C++ viva questions

**Why check the record length before decoding an Ethernet frame?**

It keeps a truncated frame from borrowing bytes from the next record or reading beyond the capture.
