# Experiment 14: Analyze Ethernet, IP, TCP & UDP Packet Formats (Wireshark)

## Goal
Capture live network traffic in Wireshark (wired/wireless) and inspect the header fields of **Ethernet II**, **IPv4**, **TCP**, and **UDP**.

---

## Steps to Perform
1. **Open Wireshark** and double-click your **Wi-Fi** or **Ethernet** adapter.
   > *Note:* Avoid the Loopback adapter for this experiment, because `127.0.0.1` loopback traffic uses a Null/Loopback header instead of an **Ethernet II** header.
2. **Generate TCP & UDP traffic** (either run Exp 10a + Exp 13 between 2 PCs, or on 1 PC simply run `nslookup google.com` in PowerShell and open any website).
3. **Stop Capture** (red square button) after 3–5 seconds.
4. **Inspect the 4 Packet Formats** in the middle **Packet Details** pane:

### 1. Ethernet II (Layer 2 — 14 bytes)
- **Destination:** 6-byte MAC address (e.g., `aa:bb:cc:dd:ee:ff`)
- **Source:** 6-byte MAC address
- **Type:** `IPv4 (0x0800)`

### 2. IPv4 (Layer 3 — 20 bytes)
- **Version:** `4`
- **Header Length (IHL):** `20 bytes` (`5`)
- **Total Length:** Packet size in bytes (IP header + payload)
- **Time to Live (TTL):** Max router hops remaining
- **Protocol:** `TCP (6)` or `UDP (17)`
- **Source Address** & **Destination Address** (32-bit IPv4 addresses)

### 3. TCP (Layer 4 — 20+ bytes) — *Filter: `tcp`*
- **Source Port** & **Destination Port**
- **Sequence Number** & **Acknowledgment Number**
- **Flags:** `SYN`, `ACK`, `PSH`, `FIN`, `RST`
- **Window:** Receiver buffer window size
- **Checksum**

### 4. UDP (Layer 4 — 8 bytes) — *Filter: `udp`*
- **Source Port** & **Destination Port**
- **Length:** UDP header (8 bytes) + data length
- **Checksum**

---

## Save for Experiment 17
To reuse this capture in `exp17_pcap_analyzer.cpp`:
1. Click **File → Save As...**
2. Change **Save as type** to **`Wireshark/tcpdump/... - pcap (*.pcap)`** (not `.pcapng`).
3. Save as `capture.pcap` in `CN LAB` and pass `capture.pcap` to `exp17_pcap_analyzer.cpp`.
