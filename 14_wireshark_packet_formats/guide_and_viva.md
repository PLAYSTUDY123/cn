# Experiment 14: Wireshark Packet Formats

**Contents**
1. Aim
2. How to perform the practical
3. Important points / likely questions for this practical
4. The idea in plain English
5. Theory you need
6. Solution (Wireshark steps with real values)
7. How to run (commands used, real output)
8. Doing it in the exam (diagram aids, common mistakes)
9. Viva questions

---

## 1. Aim

Analyze packet formats of Ethernet, IP, TCP and UDP captured using Wireshark/Fiddler for traffic analysis tool in peer to peer mode for wired and wireless networks.

---

## 2. How to perform the practical

| Files | Tools |
|---|---|
| None. There is no program to write. | Wireshark, a terminal (Command Prompt on Windows), a browser, and if possible a second laptop/PC on the same network (the "peer") |

The lab PCs are **Windows**, so every step below is for **Windows Command Prompt** first. "On Mac:" lines are only for the fallback (your own laptop). Open Command Prompt from the Start menu (type `cmd`, Enter). `cls` clears the screen.

### Step 1: Note your own IP and MAC (and your partner's IP)

```
ipconfig /all
```
Find the block for the adapter you will capture on: **Ethernet adapter Ethernet** (wired) or **Wireless LAN adapter Wi-Fi**. Note:
- **IPv4 Address**: your IP, e.g. `192.168.1.10`
- **Physical Address**: your MAC, e.g. `A4-BB-6D-12-34-56` (Wireshark shows the same bytes as `a4:bb:6d:12:34:56`)
- **Default Gateway**: the router's IP
- **DNS Servers**: where `nslookup` queries will go

Write them down. Ask your partner for their IP (they run the same command). You will match these values in the packets later.

On Mac:
```bash
ifconfig en0 | grep -E "inet |ether"
```
`inet` is your IP, `ether` is your MAC.

### Step 2: Open Wireshark and choose the interface

1. Open **Wireshark** from the Start menu. The start screen lists interfaces, each with a small live traffic graph.
2. Double-click the **real network interface** whose graph is moving:
   - **Windows lab PC:** **Ethernet** (wired) or **Wi-Fi** (wireless). Names may look like "Ethernet", "Ethernet 2", "Wi-Fi".
   - **Not** "Adapter for loopback traffic capture", and not VirtualBox / VMware adapters. Loopback has no Ethernet header, so there are no MACs to show.
   - On Mac: **Wi-Fi: en0** (not `lo0`).
3. Capture starts right away. Packets start scrolling in the top pane.
4. If the list of interfaces is **empty**, close Wireshark and reopen it with right-click > **Run as administrator** (see the table at the end of this section).

### Sample inputs (traffic to generate, and the filter to see it)

Run these while Wireshark is capturing. Type the filter in the display filter bar at the top and press **Enter** (green bar = valid, red = typo).

| Run this | What it makes | Filter to see it | What you should see |
|---|---|---|---|
| `ping 8.8.8.8` (Windows sends 4 and stops; on Mac use `ping -c 4 8.8.8.8`) | ICMP inside IPv4 inside Ethernet | `icmp` | `Echo (ping) request` and `Echo (ping) reply` pairs |
| `ping <partner's IP>` e.g. `ping 192.168.1.20` | peer-to-peer ICMP, plus ARP first | `icmp` then `arp` | request/reply pairs; ARP `Who has 192.168.1.20? Tell 192.168.1.10` |
| `ipconfig /flushdns` then `nslookup google.com` | UDP: DNS query to port 53 (flushing the cache first makes sure a real query goes out) | `dns` (or `udp`) | `Standard query ... A google.com` and `Standard query response ...` |
| open `http://example.com` in a browser (or `curl http://example.com`; curl is built into Windows 10/11) | TCP: handshake + HTTP on port 80 | `tcp.port == 80` or `http` | SYN, SYN-ACK, ACK, then `GET / HTTP/1.1` and `HTTP/1.1 200 OK` |
| (same as above) | the start of each TCP connection | `tcp.flags.syn == 1` | only the SYN and SYN-ACK packets |

Other useful filters: `eth` (all Ethernet frames), `ip` (all IPv4), `tcp` (all TCP), `udp` (all UDP), `ip.addr == 192.168.1.20` (only traffic to/from the partner).

### Step 3: Generate the traffic, then stop

1. In Command Prompt run the commands from the table:
   ```
   ping 8.8.8.8
   ping <partner's IP>
   ipconfig /flushdns
   nslookup google.com
   curl http://example.com
   ```
   On Mac: `ping -c 4 8.8.8.8`, `sudo dscacheutil -flushcache`, then the same `nslookup` and `curl`.
2. Open `http://example.com` in the browser (plain `http`, so the HTTP text is readable).
3. Click the red **Stop** square. (Optional: **File → Save As** to keep the capture.)
- **📸 Screenshot** the full Wireshark window with the packet list.

### Step 4: Ethernet II and IPv4 (on a ping packet)

1. Filter `icmp`, click an **Echo (ping) request**.
2. In the middle pane click the `>` arrow to expand **Ethernet II**, then **Internet Protocol Version 4**.
3. Click each field: its bytes light up in the bottom (hex) pane. Show this to the examiner.
- **📸 Screenshot with Ethernet II expanded.**
- **📸 Screenshot with IPv4 expanded.**

### Step 5: TCP (on the HTTP connection)

1. Filter `tcp.flags.syn == 1` to find the handshake, then right-click the SYN → **Conversation Filter → TCP** (or filter `tcp.stream eq N`, N shown in the TCP section) to see the whole connection.
2. Click the packet with `GET / HTTP/1.1` (or the SYN), expand **Transmission Control Protocol**, and expand **Flags** inside it.
- **📸 Screenshot with TCP expanded** (flags visible).
- **📸 Screenshot of the handshake** in the packet list: `SYN`, `SYN, ACK`, `ACK`.
- Optional: right-click → **Follow → TCP Stream** to show the HTTP request/response as text.

### Step 6: UDP (on the DNS query)

1. Filter `dns`, click a **Standard query** packet.
2. Expand **User Datagram Protocol**.
- **📸 Screenshot with UDP expanded.**

### Step 7: Peer-to-peer check (if you have a partner)

1. Both start Wireshark. You `ping <partner's IP>`.
2. On both machines filter `icmp`. Click the same Echo request on both: same source/destination MAC, same IP Identification, only the time differs.
3. Filter `arp`. To be sure an ARP request appears, first clear the ARP cache in an **administrator** Command Prompt with `arp -d *` (Mac: `sudo arp -a -d`), then ping again. Just before the first ping you may see `Who has <partner IP>? Tell <your IP>` (destination MAC `ff:ff:ff:ff:ff:ff`, broadcast) and the reply. That is how your PC learned the partner's MAC.
- **📸 Screenshot both Wireshark windows.**
- If time allows, repeat once on the wired network and once on Wi-Fi/hotspot. In normal mode both show **Ethernet II**.

### Wireshark part: field-by-field checklist (what to point at)

**Ethernet II** (14 bytes)
| Field | What to say |
|---|---|
| Destination | MAC of the next hop. For a website or 8.8.8.8 it is the **router's** MAC; for a ping to your partner it is the **partner's** MAC. |
| Source | your own MAC (matches "Physical Address" in `ipconfig /all`; Mac: `ether` in `ifconfig`) |
| Type | `IPv4 (0x0800)`: tells what is inside. ARP is 0x0806, IPv6 is 0x86dd. |
| (no FCS) | the network card checks and removes the 4-byte CRC, so Wireshark does not show it |

**IPv4** (20 bytes)
| Field | What to say |
|---|---|
| Version: 4, Header Length: 20 bytes (5) | first byte `45`: version 4, IHL 5 words x 4 = 20 bytes |
| Total Length | IP header + everything inside, in bytes |
| Identification, Flags, Fragment Offset | used for fragmentation; Flags/offset 0 or DF set means not fragmented |
| Time to Live | 64 from Mac/Linux, 128 from Windows; each router subtracts 1 |
| Protocol | `ICMP (1)`, `TCP (6)` or `UDP (17)`: what is inside |
| Header Checksum | error check of the IP header only |
| Source Address / Destination Address | your IP and the target's IP |

**TCP** (20 bytes + options)
| Field | What to say |
|---|---|
| Source Port / Destination Port | random high client port → 80 (HTTP) |
| Sequence Number (relative 0, and raw) | Wireshark shows relative numbers starting at 0; the raw one is the real random ISN |
| Acknowledgment Number | next byte expected from the other side |
| Header Length | 20 bytes + options (32 with timestamps, 40 to 44 in a SYN) |
| Flags | SYN, ACK, PSH, FIN, RST, URG: expand to show which are set |
| Window | how many bytes the receiver can take now (flow control) |
| Checksum, Urgent Pointer, Options | checksum covers header + data; options like MSS and window scale are in the SYN |

**UDP** (8 bytes)
| Field | What to say |
|---|---|
| Source Port / Destination Port | random client port → 53 (DNS) |
| Length | 8-byte header + data |
| Checksum | error check |
| (nothing else) | no sequence, no ACK, no handshake: that is why UDP is small and fast |

### What to say to the examiner

> "I captured on the Ethernet interface, not loopback, so every packet has an Ethernet II header. Ethernet is 14 bytes: destination MAC, source MAC and type 0x0800, which says IPv4 is inside. The IPv4 header is 20 bytes: version 4, header length, total length, TTL, protocol, checksum and the two IP addresses. Protocol 1 is ICMP for the ping, 6 is TCP for the website and 17 is UDP for the DNS query. TCP has ports, sequence and ack numbers, flags and window, and here you can see the SYN, SYN-ACK, ACK handshake. UDP has only four fields: ports, length and checksum, and no handshake. When I pinged my partner, the destination MAC was the partner's own MAC because we are on the same LAN; for 8.8.8.8 it was the router's MAC, because Ethernet only carries the frame one hop."

### If something goes wrong

| Problem | Fix |
|---|---|
| Windows: **no interfaces listed** | Close Wireshark and reopen it with right-click > **Run as administrator**. If still empty, **Npcap** (the capture driver) is missing; ask the lab assistant (it is installed by ticking Npcap in the Wireshark installer). |
| Windows: only "Adapter for loopback traffic capture" has a moving graph | The PC's network cable / Wi-Fi is not connected. Check `ipconfig` shows an IPv4 Address on Ethernet or Wi-Fi. |
| Windows: `curl` is not recognized | Older Windows. Open `http://example.com` in the browser instead. |
| Windows: `arp -d *` says "The requested operation requires elevation" | Open Command Prompt as administrator (right-click > Run as administrator), or skip it; you will still see ARP sometimes. |
| Mac: no interfaces / "no permission" | Install/enable **ChmodBPF** (comes with Wireshark), reopen Wireshark. |
| Packets have no Ethernet II line | You are on loopback. Stop and pick Ethernet / Wi-Fi. |
| Filter bar is red | Typo. Display filters use `==` and dots: `ip.addr == 8.8.8.8`, `tcp.port == 80`. (`host x` / `port 53` are capture filters, not display filters.) |
| `ping` to partner times out | Windows Firewall blocks incoming ping by default. Ping 8.8.8.8 or the Default Gateway instead, or (on the partner PC) allow "File and Printer Sharing (Echo Request - ICMPv4-In)" in Windows Defender Firewall > Advanced settings > Inbound Rules. |
| `dns` shows nothing | Windows: run `ipconfig /flushdns` and try again, or a new name: `nslookup www.wikipedia.org`. nslookup always sends plain DNS, so it shows. Mac: `sudo dscacheutil -flushcache`. |
| No HTTP packets | The site redirected to https (port 443, encrypted). Use `http://example.com`, or filter `tcp.port == 443` and analyse TCP there. |
| Packet list keeps scrolling | You forgot to press Stop. |

---

## 3. Important points / likely questions for this practical

- **What are the three panes?** **Top: the packet list**, one line per packet. **Middle: packet details**, the headers shown layer by layer as a tree. **Bottom: the raw bytes** in hex.
- **Ethernet header size and fields?** **14 bytes: destination MAC (6), source MAC (6) and type (2).** There is also a 4-byte **FCS** at the end (an error-check code), but the network card removes it, so Wireshark does not show it.
- **IPv4 header size?** **20 bytes normally, up to 60 bytes** if it carries options. The **IHL field** says the length in 4-byte blocks, so IHL 5 means 20 bytes.
- **TCP vs UDP header?** **TCP is 20 to 60 bytes** because it carries sequence and ack numbers, flags and window for reliable delivery. **UDP is always 8 bytes**: just source port, destination port, length and checksum.
- **How do you know what is inside each header?** Each header has a field that says what comes next: the **Ethernet type (0x0800 = IPv4)** and the **IPv4 protocol field (1 = ICMP, 6 = TCP, 17 = UDP)**.
- **Whose MAC is the destination when you open google.com?** **The router's MAC** (the default gateway), not Google's. A MAC address only works **inside one local network**, so the frame only goes one hop to the router, while the **IP destination stays Google's**.
- **Capture filter vs display filter?** A **capture filter** is set **before** starting and decides **what gets saved at all**. A **display filter** is typed **after** capturing and only **hides or shows** packets already captured.
- **Why does Wireshark show Seq = 0?** Wireshark shows **relative sequence numbers**: it subtracts the starting number so the connection looks like it starts at 0. The **real starting number is random**.
- **Wired vs wireless capture?** **Both show Ethernet II** in normal mode, because the **Wi-Fi driver converts the wireless frames into Ethernet format** before Wireshark sees them. Only in special **monitor mode** do you see the real 802.11 Wi-Fi headers.
- **Wireshark vs Fiddler?** **Wireshark sees every layer of every packet** (Ethernet, IP, TCP, UDP). **Fiddler only sees web (HTTP/HTTPS) requests and responses**, because it sits in the middle as a proxy for the browser.

---

## 4. The idea in plain English

There is no program to write here. The job is: make some traffic, catch it with Wireshark, open one packet, and explain every field of every header to the examiner.

Start with a simple story. You run `ping 192.168.1.1` on your laptop. Your laptop builds the message in layers, like putting a letter in envelopes:

```
 Application / ICMP   [ ping data                                ]
 Transport (TCP/UDP)  [ TCP or UDP header | data                 ]   (ping skips this layer, ICMP sits on IP)
 Network  (IP)        [ IP header | TCP/UDP header | data        ]
 Data link(Ethernet)  [ Eth header | IP header | TCP/UDP | data | FCS ]
 Physical             01011000101011... on the cable or radio
```

Each layer adds its header in front. This is **encapsulation**. The receiver peels the envelopes off in the reverse order (**decapsulation**). Wireshark captures the full frame at the bottom and then shows you the envelopes one by one in its middle pane, outermost first:

```
 +- Wireshark window ----------------------------------------------------------+
 | TOP: packet list      No. Time  Source        Destination   Proto  Info      |
 |                        2  2.01  192.168.1.10  192.168.1.1   DNS    query A.. |
 +-----------------------------------------------------------------------------+
 | MIDDLE: packet details (one line per layer, click > to expand)              |
 |   > Frame 2: 71 bytes on wire                                                |
 |   > Ethernet II, Src: aa:bb:cc:dd:ee:ff, Dst: 00:11:22:33:44:55              |
 |   > Internet Protocol Version 4, Src: 192.168.1.10, Dst: 192.168.1.1         |
 |   > User Datagram Protocol, Src Port: 49921, Dst Port: 53                    |
 |   > Domain Name System (query)                                               |
 +-----------------------------------------------------------------------------+
 | BOTTOM: packet bytes  0000  00 11 22 33 44 55 aa bb cc dd ee ff 08 00 45 00  |
 +-----------------------------------------------------------------------------+
```

Click any field in the middle pane and Wireshark highlights its bytes in the bottom pane. That link between "field name" and "raw bytes" is exactly what the examiner wants you to understand.

"Peer to peer mode" just means two machines talking directly to each other on the same network: your laptop and your friend's laptop on the same lab switch, the same Wi-Fi, or joined by one cable. You ping or send something to the peer and watch it in Wireshark on both sides.

```
   Laptop A                     switch / Wi-Fi AP                  Laptop B
 192.168.1.10   -----------------------[ ]-----------------------  192.168.1.20
 MAC aa:bb:..                                                      MAC 11:22:..
   ping 192.168.1.20   ---- Echo request ---->
                       <--- Echo reply -------
 (Wireshark running on A shows both; Ethernet dst MAC = B's MAC directly)
```

All the real values in this guide come from a capture made on a MacBook on Wi-Fi (interface en0) on 2026-12-06. MAC addresses and local IPs are replaced with example values (aa:bb:cc:dd:ee:ff for the laptop, 00:11:22:33:44:55 for the router, 192.168.1.x for the LAN); your own will differ.

---

## 5. Theory you need

### Encapsulation and the unit names

| Layer | Header added | Unit is called | Address used |
|-------|--------------|----------------|--------------|
| Transport | TCP / UDP | segment / datagram | port number |
| Network | IP | packet | IP address |
| Data link | Ethernet | frame | MAC address |

### Ethernet II frame

```
+----------+----------+---------+--------------------------+--------+
| Dest MAC | Src MAC  | Type    | Payload (IP packet etc.) | FCS    |
| 6 bytes  | 6 bytes  | 2 bytes | 46 to 1500 bytes         | 4 bytes|
+----------+----------+---------+--------------------------+--------+
 (before this on the wire: Preamble 7 B + SFD 1 B, never shown in Wireshark)
 Header = 14 bytes. Min frame 64 B, max 1518 B (with FCS).
```

| Field | Meaning |
|-------|---------|
| Destination MAC | 48-bit hardware address of the next hop (the peer, or the router if the target is on the internet). ff:ff:ff:ff:ff:ff = broadcast. |
| Source MAC | sender's NIC address. First 3 bytes = OUI (vendor), Wireshark prints the vendor name, e.g. `TpLinkTechno_12:34:56`. |
| Type (EtherType) | what is inside: **0x0800 IPv4, 0x0806 ARP, 0x86DD IPv6**. |
| Payload | 46 to 1500 bytes (1500 = MTU). Padded up to 46 if smaller. |
| FCS | 4-byte CRC-32 for error detection. The NIC checks and removes it, so Wireshark normally does not show it. |

### IPv4 header (20 bytes minimum)

```
 0       4       8              16  19                        31
+-------+-------+---------------+---+--------------------------+
|Version|  IHL  |  DSCP / ECN   |      Total Length (16)       |
|  (4)  |  (4)  |     (8)       |                              |
+-------+-------+---------------+---+--------------------------+
|      Identification (16)      |Flg|  Fragment Offset (13)    |
|                               |(3)|                          |
+---------------+---------------+---+--------------------------+
|   TTL (8)     | Protocol (8)  |    Header Checksum (16)      |
+---------------+---------------+------------------------------+
|                  Source IP Address (32)                      |
+--------------------------------------------------------------+
|                Destination IP Address (32)                   |
+--------------------------------------------------------------+
|              Options (0-40 bytes, rarely used)               |
+--------------------------------------------------------------+
```

| Field | Bits | Meaning |
|-------|------|---------|
| Version | 4 | 4 for IPv4 |
| IHL | 4 | header length in 32-bit words; 5 = 20 bytes, max 15 = 60 bytes |
| DSCP/ECN (old name TOS) | 8 | priority / QoS (6 bits) and congestion notification (2 bits) |
| Total Length | 16 | header + data in bytes, max 65535 |
| Identification | 16 | same number on all fragments of one packet |
| Flags | 3 | reserved, DF (Don't Fragment), MF (More Fragments) |
| Fragment Offset | 13 | position of this fragment, in 8-byte units |
| TTL | 8 | hop limit; each router subtracts 1, packet dropped at 0 (stops loops). Windows starts at 128, Linux/macOS at 64 |
| Protocol | 8 | what is inside: 1 ICMP, 6 TCP, 17 UDP |
| Header Checksum | 16 | error check of the header only, recomputed at every router (TTL changes) |
| Source / Destination IP | 32 each | sender and final receiver |

### TCP header (20 bytes minimum)

```
 0                              16                              31
+-------------------------------+-------------------------------+
|       Source Port (16)        |     Destination Port (16)     |
+-------------------------------+-------------------------------+
|                    Sequence Number (32)                       |
+---------------------------------------------------------------+
|                 Acknowledgement Number (32)                   |
+-------+-------+---------------+-------------------------------+
| Data  | Rsvd  | C E U A P R S F |        Window Size (16)     |
|Offset4|   4   | W C R C S S Y I |                             |
|       |       | R E G K H T N N |                             |
+-------+-------+---------------+-------------------------------+
|        Checksum (16)          |     Urgent Pointer (16)       |
+-------------------------------+-------------------------------+
|                Options (0-40 bytes) + padding                 |
+---------------------------------------------------------------+
```

| Field | Bits | Meaning |
|-------|------|---------|
| Source / Destination port | 16 each | which application (80 HTTP, 443 HTTPS, 22 SSH; client uses a random high port) |
| Sequence number | 32 | number of the first data byte in this segment (random start, ISN) |
| Acknowledgement number | 32 | next byte expected from the other side (valid when ACK flag set) |
| Data offset (header length) | 4 | header length in 32-bit words (5 = 20 bytes) |
| Reserved | 4 | must be zero |
| Flags | 8 | CWR, ECE (congestion), URG (urgent data), ACK, PSH (push to app now), RST (abort), SYN (start, sync seq numbers), FIN (finish) |
| Window | 16 | how many bytes the receiver can accept now (flow control) |
| Checksum | 16 | error check over header + data + pseudo-header (IPs) |
| Urgent pointer | 16 | where urgent data ends, only if URG set |
| Options | var | MSS, window scale, SACK permitted, timestamps (mostly in SYN) |

3-way handshake: `SYN` > `SYN, ACK` > `ACK`. Close: `FIN, ACK` > `ACK` from each side.

### UDP header (8 bytes)

```
 0                              16                              31
+-------------------------------+-------------------------------+
|       Source Port (16)        |     Destination Port (16)     |
+-------------------------------+-------------------------------+
|         Length (16)           |         Checksum (16)         |
+-------------------------------+-------------------------------+
|                          Data ...                             |
```

| Field | Meaning |
|-------|---------|
| Source / Destination port | application (53 DNS, 67/68 DHCP, 123 NTP, 69 TFTP) |
| Length | header + data in bytes (minimum 8) |
| Checksum | error check (optional in IPv4, 0 = not used) |

No sequence numbers, no ACKs, no handshake: that is why UDP is fast and small but unreliable.

### Wired vs wireless capture

- **Wired (Ethernet port):** Wireshark shows exactly what is on the cable: `Ethernet II` header.
- **Wireless, normal mode (what you will do):** The real radio frame has an **802.11 header** (frame control, duration, 3 or 4 MAC addresses, sequence control) and is encrypted (WPA2/WPA3). But the Wi-Fi driver decrypts it and converts it to a fake Ethernet II header before handing it to the OS. So capturing on Wi-Fi `en0` (Mac) or `Wi-Fi` (Windows) still shows **Ethernet II**, with the same 14-byte header. Our real capture below was taken over Wi-Fi and says `Ethernet II`.
- **Wireless, monitor mode:** The card listens to raw radio. Now Wireshark shows `Radiotap` (signal strength, channel, data rate) + `IEEE 802.11` header + LLC/SNAP, and also beacons, probe requests and ACK frames. Data frames are encrypted, so you cannot see IP/TCP inside unless you give Wireshark the Wi-Fi password. On macOS tick "Monitor mode" in Capture > Options for en0 (you get disconnected while it runs). Most Windows lab PCs cannot do monitor mode.

```
 802.11 (monitor mode) data frame:
+----------+--------+------+------+------+---------+---------+------------------+-----+
| Frame    |Duration|Addr1 |Addr2 |Addr3 | Seq ctl | LLC/SNAP| IP packet ...    | FCS |
| Control 2|  2     |  6   |  6   |  6   |  2      | 8       | (encrypted)      |  4  |
+----------+--------+------+------+------+---------+---------+------------------+-----+
 Addr1 = receiver, Addr2 = transmitter, Addr3 = BSSID / final dest (depends on To/From DS bits)
```

- **Loopback (lo0 / "Adapter for loopback traffic"):** traffic to 127.0.0.1 never touches a NIC, so there is no Ethernet header. On macOS Wireshark shows `Null/Loopback` (a 4-byte family field) instead. So for Ethernet analysis, **never** capture on loopback; capture on en0 / Ethernet and talk to a real other host.

### Fiddler

Fiddler is an **HTTP/HTTPS debugging proxy**. Your browser sends its requests through Fiddler (it sets itself as the system proxy on 127.0.0.1:8888), so Fiddler sees whole HTTP requests and responses: method, URL, headers, cookies, body, status code, timing. With its own certificate installed it can even decrypt HTTPS. But it only lives at the **application layer**: it never sees Ethernet frames, IP headers, TCP flags or UDP (so no DNS). That is why the header analysis in this experiment is done in Wireshark; Fiddler is just mentioned as the "app-level" traffic analyser.

| | Wireshark | Fiddler |
|-|-----------|---------|
| Works at | all layers (2 to 7), packet sniffer | layer 7 only, HTTP(S) proxy |
| Sees | every frame on the interface | only HTTP/HTTPS through the proxy |
| Ethernet/IP/TCP/UDP headers | yes | no |
| HTTPS content | encrypted (unless keys given) | decrypted (with its root cert) |
| Can modify traffic | no, read-only | yes, breakpoints / edit requests |

---

## 6. Solution (Wireshark steps)

### Step 0. Setup

- **Windows lab PC:** Wireshark installs **Npcap** (the capture driver), keep it ticked. Your IP/MAC: `ipconfig /all` (Physical Address = MAC). Interfaces are called `Ethernet`, `Wi-Fi`, `Adapter for loopback traffic capture`. Clear the ARP cache to see ARP: `arp -d *` (admin Command Prompt). Flush the DNS cache: `ipconfig /flushdns`.
- **macOS (fallback):** install Wireshark, and when asked also install **ChmodBPF** (lets you capture without sudo). Find your own IP and MAC: `ifconfig en0` (lines `inet` and `ether`). Router: `netstat -rn | grep default`.

### Step 1. Choose the interface

Open Wireshark. The start screen lists interfaces with a small live traffic graph (sparkline). Pick the one that is moving:
- Lab PC (Windows): **Ethernet** (or **Wi-Fi** if the PC is on wireless).
- Mac: **Wi-Fi: en0** (or `en5/en6...` for a USB Ethernet adapter).
- Not **Loopback: lo0**, unless you only want to watch your own Java client/server on 127.0.0.1 (no Ethernet header there).

Double-click it. Capture starts.

### Step 2. Generate traffic

Peer-to-peer (with a friend's laptop on the same LAN/Wi-Fi, IP say 192.168.1.20):
```
ping 192.168.1.20           ICMP inside IP inside Ethernet. Also triggers ARP first.
```
Plus:
```
nslookup google.com         UDP: DNS query to port 53
open http://example.com     TCP: handshake + HTTP on port 80 (use https sites for port 443)
                            (or: curl http://example.com)
```
Then press the red square to stop. (Optional: File > Save As to keep it.)

### Step 3. Display filters (type in the green bar at the top, press Enter)

| Filter | Shows |
|--------|-------|
| `eth` | every Ethernet frame |
| `eth.addr == 00:11:22:33:44:55` | frames to/from one MAC |
| `arp` | ARP request/reply (who has 192.168.1.1?) |
| `ip` | IPv4 only |
| `ip.addr == 192.168.1.20` | traffic to/from the peer |
| `ip.src == 192.168.1.10` | only packets I sent |
| `icmp` | ping requests/replies |
| `tcp` | all TCP |
| `udp` | all UDP |
| `dns` | DNS queries/responses (udp port 53) |
| `tcp.port == 80` / `http` | web traffic |
| `tcp.flags.syn == 1` | SYN and SYN-ACK (connection starts) |
| `tcp.flags.syn == 1 && tcp.flags.ack == 0` | only the first SYN |
| `tcp.stream eq 0` | the whole first TCP conversation |
| `ip.addr == 192.168.1.20 && icmp` | combine with `&&`, `||`, `!` |

Green bar = valid filter, red = typo. (Capture filters, set before starting, use a different syntax: `host 192.168.1.20`, `port 53`.)

Handy extras: right-click a packet > **Follow > TCP Stream** to see the whole conversation as text; **Statistics > Protocol Hierarchy** to see the mix of protocols; **Statistics > Conversations** to see who talked to whom.

### Step 4. Analyse the four headers (real values)

Pick a packet, expand each layer in the middle pane, click each field and read it out.

**4a. Ethernet II** (filter `udp`, packet: DNS query)
```
Ethernet II, Src: aa:bb:cc:dd:ee:ff (aa:bb:cc:dd:ee:ff), Dst: 00:11:22:33:44:55 (00:11:22:33:44:55)
    Destination: 00:11:22:33:44:55 (00:11:22:33:44:55)
        .... ..0. .... .... .... .... = LG bit: Globally unique address (factory default)
        .... ...0 .... .... .... .... = IG bit: Individual address (unicast)
    Source: aa:bb:cc:dd:ee:ff (aa:bb:cc:dd:ee:ff)
        .... ..1. .... .... .... .... = LG bit: Locally administered address (this is NOT the factory default)
        .... ...0 .... .... .... .... = IG bit: Individual address (unicast)
    Type: IPv4 (0x0800)
Bytes: 00 11 22 33 44 55 | aa bb cc dd ee ff | 08 00
```
How to explain: destination is the router (on a real capture Wireshark looks up the first 3 bytes, the OUI, and prints the vendor name in front of the MAC). The DNS server is 192.168.1.1, which is the router itself, so the dst MAC is the router's. Even for packets going to a website, the dst MAC is still the router's, because Ethernet only carries the frame one hop. Source is my Mac; the "locally administered" bit is set because macOS uses a private (random) Wi-Fi MAC. Type 0x0800 says IPv4 follows. No FCS line, since the NIC stripped it.

**4b. IPv4** (same packet)
```
Internet Protocol Version 4, Src: 192.168.1.10, Dst: 192.168.1.1
    0100 .... = Version: 4
    .... 0101 = Header Length: 20 bytes (5)
    Differentiated Services Field: 0x00 (DSCP: CS0, ECN: Not-ECT)
    Total Length: 57
    Identification: 0x3266 (12902)
    000. .... = Flags: 0x0
        0... .... = Reserved bit: Not set
        .0.. .... = Don't fragment: Not set
        ..0. .... = More fragments: Not set
    ...0 0000 0000 0000 = Fragment Offset: 0
    Time to Live: 64
    Protocol: UDP (17)
    Header Checksum: 0xc4f2 [validation disabled]
    Source Address: 192.168.1.10
    Destination Address: 192.168.1.1
Bytes: 45 00 00 39 32 66 00 00 40 11 c4 f2 c0 a8 01 0a c0 a8 01 01
```
How to explain: first byte `45` = version 4, IHL 5 (20 bytes). Total length 0x0039 = 57 = 20 IP + 8 UDP + 29 DNS. TTL 0x40 = 64 (macOS default). Protocol 0x11 = 17 = UDP. `c0 a8 01 0a` = 192.168.1.10. Flags 0 and offset 0: not fragmented. For the ping capture (filter `icmp`) the same fields show `Total Length: 84`, `Protocol: ICMP (1)`, `Time to Live: 64`.

**4c. TCP** (filter `tcp.stream eq 0`, packet: HTTP GET, flags PSH+ACK)
```
Transmission Control Protocol, Src Port: 57822, Dst Port: 80, Seq: 1, Ack: 1, Len: 74
    Source Port: 57822
    Destination Port: 80
    Sequence Number: 1    (relative sequence number)
    Sequence Number (raw): 4004683589
    Acknowledgment Number: 1    (relative ack number)
    Acknowledgment number (raw): 2038827847
    1000 .... = Header Length: 32 bytes (8)
    Flags: 0x018 (PSH, ACK)
    Window: 2061
    [Calculated window size: 131904]
    Checksum: 0x9795 [unverified]
    Urgent Pointer: 0
    Options: (12 bytes), No-Operation (NOP), No-Operation (NOP), Timestamps
```
And the first packet of that stream (filter `tcp.flags.syn == 1`):
```
Transmission Control Protocol, Src Port: 57822, Dst Port: 80, Seq: 0, Len: 0
    Sequence Number: 0    (relative sequence number)
    Sequence Number (raw): 4004683588
    Acknowledgment Number: 0
    1011 .... = Header Length: 44 bytes (11)
    Flags: 0x0c2 (SYN, ECE, CWR)
    Window: 65535
    Options: (24 bytes), Maximum segment size, No-Operation (NOP), Window scale, ...
        TCP Option - Maximum segment size: 1460 bytes
        TCP Option - Window scale: 6 (multiply by 64)
```
How to explain: client port 57822 is a random ephemeral port, server port 80 is HTTP. Wireshark shows **relative** sequence numbers (starting at 0) to make reading easier; the raw ISN was 4004683588. SYN consumes one number, so the GET starts at raw 4004683589 (relative 1). Header length 32 = 20 fixed + 12 bytes of timestamp options. Window 2061 x 64 (scale from the SYN) = 131904 bytes. Len 74 = the HTTP request bytes. The full stream in the packet list:
```
57822 → 80 [SYN, ECE, CWR] Seq=0 Win=65535 Len=0 MSS=1460 WS=64
80 → 57822 [SYN, ACK, ECE] Seq=0 Ack=1 Win=65535 Len=0 MSS=1400
57822 → 80 [ACK] Seq=1 Ack=1 Win=131904 Len=0
GET / HTTP/1.1
80 → 57822 [ACK] Seq=1 Ack=75 ...
HTTP/1.1 200 OK  (text/html)
57822 → 80 [FIN, ACK] Seq=75 Ack=938
80 → 57822 [FIN, ACK] Seq=938 Ack=76
57822 → 80 [ACK] Seq=76 Ack=939
```

**4d. UDP** (filter `dns`, the DNS query)
```
User Datagram Protocol, Src Port: 49921, Dst Port: 53
    Source Port: 49921
    Destination Port: 53
    Length: 37
    Checksum: 0xeada [unverified]
    UDP payload (29 bytes)
Bytes: c3 01 00 35 00 25 ea da
```
How to explain: only four fields. 0x0035 = 53 = DNS. Length 0x25 = 37 = 8 header + 29 DNS. Compare with TCP: no seq/ack/flags/window, and no handshake packets before it: one query, one response.

### Step 5. Peer-to-peer comparison

Ping your partner's laptop and look at both Wireshark windows:
- On A, Echo request has `Src MAC = A`, `Dst MAC = B` (direct, same LAN). On B, the very same frame arrives with the same MACs and the same IP ID; only the timestamps differ.
- Just before the first ping you may see **ARP**: `Who has 192.168.1.20? Tell 192.168.1.10` (dst MAC ff:ff:ff:ff:ff:ff, type 0x0806) and the reply. That is how A learned B's MAC.
- TTL arrives as 64 (or 128 from Windows) because there is no router in between.
- Do it once over the lab cable (wired) and once over Wi-Fi/hotspot (wireless) and point out that in normal mode both show Ethernet II.

---

## 7. How to run

On the **Windows lab PC** you don't need any of this: everything is done in the Wireshark window (section 2), with `ping`, `ipconfig /flushdns`, `nslookup` and `curl` in Command Prompt. If you want the command-line version on Windows, `tshark` is in `C:\Program Files\Wireshark\` (run `"C:\Program Files\Wireshark\tshark" -D` to list interfaces).

The commands used to make the real captures quoted above (Mac, terminal):

```bash
ifconfig en0 | grep -E "inet |ether"     # my IP and MAC
tshark -D                                # list interfaces (Wireshark's CLI)
tshark -i en0 -a duration:8 -F pcap -w en0.pcap -f "tcp or udp"
#   meanwhile in another terminal:
nslookup example.com
curl http://example.com
tshark -r en0.pcap -Y "dns || tcp.port==80"           # same display filters as Wireshark
```

Real output of the last command (relevant lines):
```
916  192.168.1.10 → 192.168.1.1    DNS  Standard query 0xfec8 A example.com
922  192.168.1.1 → 192.168.1.10    DNS  Standard query response 0xfec8 A example.com A 104.20.23.154 A 172.66.147.243
961  192.168.1.10 → 104.20.23.154  TCP  57822 → 80 [SYN, ECE, CWR] Seq=0 Win=65535 Len=0 MSS=1460 WS=64 ...
969  104.20.23.154 → 192.168.1.10  TCP  80 → 57822 [SYN, ACK, ECE] Seq=0 Ack=1 Win=65535 Len=0 MSS=1400 ...
970  192.168.1.10 → 104.20.23.154  TCP  57822 → 80 [ACK] Seq=1 Ack=1 Win=131904 Len=0 ...
971  192.168.1.10 → 104.20.23.154  HTTP GET / HTTP/1.1
976  104.20.23.154 → 192.168.1.10  HTTP HTTP/1.1 200 OK  (text/html)
```

Ping capture (filter `icmp`):
```
1  192.168.1.10 → 192.168.1.1    ICMP 98 Echo (ping) request  id=0x3651, seq=0/0, ttl=64
2  192.168.1.1 → 192.168.1.10    ICMP 98 Echo (ping) reply    id=0x3651, seq=0/0, ttl=64 (request in 1)
```
98 bytes = 14 Ethernet + 20 IP + 8 ICMP + 56 data.

Loopback capture of `ping 127.0.0.1`: Wireshark's Frame section says `Encapsulation type: NULL/Loopback (15)`, and there is no Ethernet II line at all.

Tip: save your own capture (File > Save As) before the exam and keep it with you; you can open it in Wireshark (File > Open) to practise or to show packets if the lab network is quiet.

---

## 8. Doing it in the exam

**Diagram memory aids**
- Ethernet: **6-6-2** + 46..1500 + 4.
- IPv4: 5 rows of 32 bits: `Ver IHL TOS Len | ID Flags Offset | TTL Proto Checksum | Src | Dst`.
- TCP: `Ports | Seq | Ack | Off Rsv Flags Window | Checksum Urgent`, flags "**U A P R S F**" (Unskilled Attackers Pester Real Security Folks).
- UDP: `Ports | Length Checksum`. Two rows, 8 bytes.

**Common mistakes**
- Capturing on loopback and then looking for MAC addresses.
- Typing a filter in the wrong box (capture filter vs display filter) or mixing syntaxes (`port 53` is a capture filter; `udp.port == 53` is a display filter).
- Saying the dst MAC of a google.com packet is Google's MAC. It is the router's (next hop).
- Reading relative sequence numbers as if they were the real ones.
- Saying Wi-Fi capture shows 802.11 headers; only in monitor mode.
- Forgetting to stop the capture: the list keeps scrolling.

---

## 9. Viva questions

1. **What is Wireshark?** Wireshark is a **free packet analyser (sniffer)**. It **captures every frame going in and out of a network card and decodes each layer** so you can read it.
2. **What are the three panes?** **Top: the packet list**, one line per packet. **Middle: the packet details**, each header as an expandable tree. **Bottom: the raw bytes** in hex and ASCII. Clicking a field in the middle highlights its bytes at the bottom.
3. **Capture filter vs display filter?** A **capture filter** (like `host 10.0.0.5`) is set **before** capturing and decides **what gets saved**. A **display filter** (like `ip.addr == 10.0.0.5`) is used **after** and only **hides or shows packets that were already captured**. They also use different spellings.
4. **What is promiscuous mode?** Normally a network card **ignores frames that are not addressed to its own MAC**. In promiscuous mode it **passes every frame it sees to Wireshark**. On a switched network you still mostly see only your own traffic plus broadcasts, because the switch only sends you your frames.
5. **What is monitor mode?** It is a **Wi-Fi-only mode where the card listens to all wireless frames on a channel without joining any network**. Then Wireshark shows the **real 802.11 Wi-Fi headers** instead of Ethernet II.
6. **Size of the Ethernet header and its fields?** **14 bytes: destination MAC (6), source MAC (6), EtherType (2).** There is also a **4-byte FCS at the end**, an error-check code.
7. **What EtherType values do you know?** **0x0800 is IPv4, 0x0806 is ARP, 0x86DD is IPv6**, and 0x8100 means a VLAN tag. The EtherType tells **what is inside the frame**.
8. **Why is the minimum Ethernet payload 46 bytes?** So that the **whole frame is at least 64 bytes**. In old shared Ethernet, the sender must still be sending when a collision signal comes back from the far end of the cable; a frame shorter than 64 bytes could **finish before the collision is detected**.
9. **Why don't we see the FCS in Wireshark?** The FCS is the **CRC error check at the end of the frame**. The **network card checks it and removes it** before passing the frame to the PC, so Wireshark never gets it.
10. **Minimum and maximum IPv4 header size?** **20 bytes minimum and 60 bytes maximum.** The IHL field counts in 4-byte blocks: **IHL 5 = 20 bytes, IHL 15 = 60 bytes**.
11. **What is TTL and why does it exist?** TTL (**Time To Live**) is a **counter that every router decreases by 1**. When it reaches 0 the packet is thrown away and an error message is sent back. It exists so that a packet **caught in a routing loop does not go round forever**. Traceroute also uses it.
12. **What does the Protocol field contain?** It says **which protocol is inside the IP packet**: **1 = ICMP (ping), 6 = TCP, 17 = UDP**.
13. **TCP header size and key fields?** **20 to 60 bytes.** Key fields: **source and destination port, sequence number, acknowledgement number, header length, flags (SYN, ACK, FIN...), window, checksum**, urgent pointer and options.
14. **What are relative sequence numbers?** The real starting sequence number is a **big random number**. Wireshark **subtracts it so each connection appears to start at 0**, which is easier to read. The real one is shown as "raw".
15. **Explain the 3-way handshake from your capture.** First the client sends **SYN** ("I want to connect, my number is x"). The server replies **SYN-ACK** ("OK, my number is y, I expect x+1 next"). The client sends **ACK** ("I expect y+1 next"). In my capture with relative numbers it shows **Seq=0, then Seq=0 Ack=1, then Seq=1 Ack=1**.
16. **Why is the UDP header only 8 bytes?** Because **UDP does not set up a connection and does not resend lost data**, so it needs no sequence numbers, ACKs or flags. It only has **ports, length and checksum** (a checksum is a small number calculated from the data to detect if it got corrupted).
17. **When you open google.com, whose MAC is in the destination field?** **The router's MAC** (the default gateway). A MAC address only works **inside one local network**, so the frame just goes to the router; the **IP destination is still Google's**, and each router puts a new Ethernet header on the next hop.
18. **Wireshark vs Fiddler?** **Wireshark sees all layers of every packet** on the network card. **Fiddler is a web proxy**: it only sees **HTTP and HTTPS requests and responses** (it can even decrypt and change them), but it **cannot show Ethernet, IP, TCP or UDP headers**.
