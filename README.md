# CN Practical Exam Workspace (C++ & Cisco Packet Tracer)

Organized workspace combining:
- **R version (`R_version/`)**: Standalone Windows C++ programs (each `.cpp` file includes conceptual **Pseudocode** and a detailed **Explanation** at the bottom) and Cisco Packet Tracer `.pkt` files.
- **K version (`K_version/`)**: Cross-platform C++17 implementations using `Socket.h`, plus step-by-step guides, screenshots, and the printable cheat sheet.
- **`instruction.txt`** inside every experiment folder with exact compile/run commands, sample inputs, Wireshark filters, and Packet Tracer steps.

> **Note:** Experiment 16 (DNS Lookup) was skipped as requested.

---

## Quick Index of Experiments

| Exp # | Folder | Type | Port / Tool |
|---|---|---|---|
| **0** | [00_socket_basics](file:///c:/Users/harsh/Documents/cnprac/00_socket_basics/instruction.txt) | Reference (`Socket.h` & socket flow) | TCP / UDP |
| **1** | [01_line_encoding](file:///c:/Users/harsh/Documents/cnprac/01_line_encoding/instruction.txt) | **C++ (2D Matrix)** — Unipolar, Polar NRZ-L/I, AMI, Manchester, Diff. Manchester | Standalone |
| **2A** | [02A_small_network_and_commands_cpt](file:///c:/Users/harsh/Documents/cnprac/02A_small_network_and_commands_cpt/instruction.txt) | **Cisco Packet Tracer** + 10 Windows networking commands | `lan_lab.pkt` + CMD |
| **2B** | [02B_switch_router_config_cpt](file:///c:/Users/harsh/Documents/cnprac/02B_switch_router_config_cpt/instruction.txt) | **Cisco Packet Tracer** — Switch & Router config + port assignment | `lan_lab.pkt` |
| **3** | [03_hamming_code](file:///c:/Users/harsh/Documents/cnprac/03_hamming_code/instruction.txt) | **Socket (C++)** + Wireshark — Hamming Code (12,8) / (11,7) | UDP 9003 / TCP 5050 |
| **4** | [04_crc](file:///c:/Users/harsh/Documents/cnprac/04_crc/instruction.txt) | **Socket (C++)** + Wireshark — CRC error detection | UDP 9004 / TCP 5050 |
| **5** | [05_one_bit_arq](file:///c:/Users/harsh/Documents/cnprac/05_one_bit_arq/instruction.txt) | **Socket (C++)** + Wireshark — One-Bit (Stop-and-Wait) ARQ | UDP 9005 / TCP 5001 |
| **6** | [06_go_back_n](file:///c:/Users/harsh/Documents/cnprac/06_go_back_n/instruction.txt) | **Socket (C++)** + Wireshark — Go-Back-N Sliding Window | UDP 9006 / TCP 5002 |
| **7** | [07_selective_repeat](file:///c:/Users/harsh/Documents/cnprac/07_selective_repeat/instruction.txt) | **Socket (C++)** + Wireshark — Selective Repeat Sliding Window | UDP 9007 / TCP 5003 |
| **8** | [08_ospf_cpt](file:///c:/Users/harsh/Documents/cnprac/08_ospf_cpt/instruction.txt) | **Cisco Packet Tracer** — Single-Area OSPFv2 (+ optional Dijkstra C++) | `router_ospf.pkt` |
| **9** | [09_rip_cpt](file:///c:/Users/harsh/Documents/cnprac/09_rip_cpt/instruction.txt) | **Cisco Packet Tracer** — Dynamic Routing via RIPv2 (+ optional Bellman-Ford C++) | `router_rip.pkt` |
| **10** | [10_tcp_hello_and_file_transfer](file:///c:/Users/harsh/Documents/cnprac/10_tcp_hello_and_file_transfer/instruction.txt) | **Socket (C++)** + Wireshark — TCP Hello & Text File Transfer | TCP 8080, 8081 / 5010 |
| **11** | [11_tcp_calculator](file:///c:/Users/harsh/Documents/cnprac/11_tcp_calculator/instruction.txt) | **Socket (C++)** + Wireshark — TCP Arithmetic & Trig Calculator | TCP 8082, 8083 / 5011 |
| **12** | [12_tcp_audio_video_transfer](file:///c:/Users/harsh/Documents/cnprac/12_tcp_audio_video_transfer/instruction.txt) | **Socket (C++)** + Wireshark — TCP Audio & Video Transfer | TCP 8084 / 5012 |
| **13** | [13_udp_file_transfer](file:///c:/Users/harsh/Documents/cnprac/13_udp_file_transfer/instruction.txt) | **Socket (C++)** + Wireshark — UDP File Transfer (Script, Text, Audio, Video) | UDP 8085 / 5013 |
| **14** | [14_wireshark_packet_formats](file:///c:/Users/harsh/Documents/cnprac/14_wireshark_packet_formats/instruction.txt) | **Wireshark Only** — Analyze Ethernet II, IPv4, TCP & UDP headers | Wireshark |
| **15** | [15_subnetting_cpt](file:///c:/Users/harsh/Documents/cnprac/15_subnetting_cpt/instruction.txt) | **Cisco Packet Tracer** — Subnetting (/25 & /26) + IP scheme testing | `subnetting.pkt` |
| **17** | [17_packet_analyzer_program](file:///c:/Users/harsh/Documents/cnprac/17_packet_analyzer_program/instruction.txt) | **C++ Program** — Parse Ethernet, IPv4, TCP, UDP from `.pcap` or Hex Stream | `.pcap` / Hex |
| **18** | [18_tcp_multithreaded_chat](file:///c:/Users/harsh/Documents/cnprac/18_tcp_multithreaded_chat/instruction.txt) | **Socket (C++)** + Wireshark — TCP Multithreaded Chat | TCP 8086 / 5018 |
| **19** | [19_udp_multithreaded_chat](file:///c:/Users/harsh/Documents/cnprac/19_udp_multithreaded_chat/instruction.txt) | **Socket (C++)** + Wireshark — UDP Multithreaded Chat | UDP 8087 / 5019 |

Also see [CN-Cheat-Sheet-Print.pdf](file:///c:/Users/harsh/Documents/cnprac/CN-Cheat-Sheet-Print.pdf) for quick exam formulas & commands.
