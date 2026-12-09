# Experiment 2A: Small Network with a Switch, Ping, Simulation, and Network Commands

**Contents**
1. Aim
2. How to perform the practical
3. Important points / likely questions
4. The idea in plain English
5. Theory you need
6. Solution summary (IP plan)
7. Verify
8. Network commands
9. Viva questions

---

## 1. Aim

Set up a small wired and wireless network of 2 to 4 computers using Hub/Switch/Access point. It includes installation of LAN Cards, Preparation of Cables/ Installation and Configuration of Access Point, Assigning unique IP addresses and use of ping utility. Hands on for network commands - ping, pathping, ipconfig/ifconfig, arp, netstat, nbtstat, nslookup, route, traceroute/tracert, nmap.

(Switch and router configuration, which is 2B, is in the sibling folder `../02B-switch-router-config/`.)

---

## 2. How to perform the practical

This follows the class solution exactly. There are two parts:

- **Part A (Packet Tracer):** 3 PCs on one switch, give IPs, ping, then watch the ping in Simulation mode.
- **Part B (real Windows lab PC):** run the 10 network commands in Command Prompt.

**Tools:** Cisco Packet Tracer, plus Command Prompt on the lab Windows PC.
**Devices needed in PT:** 1 switch (2960-24TT), 3 PCs (PC-PT). No router.

Menu names may differ a little between PT versions. If you can't find something, hover over the icons in the bottom-left box: PT shows the name.

### Topology at a glance

![Topology: PC0, PC1, PC2 connected to Switch0 (2960-24TT)](images/01-topology.png)

Three PCs, each with one black straight-through cable to Switch0. All link lights are green.

| From | Port | To | Port | Cable |
|---|---|---|---|---|
| PC0 | FastEthernet0 | Switch0 | FastEthernet0/1 | Copper Straight-Through |
| PC1 | FastEthernet0 | Switch0 | FastEthernet0/2 | Copper Straight-Through |
| PC2 | FastEthernet0 | Switch0 | FastEthernet0/3 | Copper Straight-Through |

(The class PDF doesn't fix the switch port numbers. Any free Fa0/x port works. Using 0/1, 0/2, 0/3 keeps it neat.)

| Setting | PC0 | PC1 | PC2 |
|---|---|---|---|
| IPv4 Address | 192.168.1.1 | 192.168.1.2 | 192.168.1.3 |
| Subnet Mask | 255.255.255.0 | 255.255.255.0 | 255.255.255.0 |
| Default Gateway | 0.0.0.0 (leave blank) | 0.0.0.0 (leave blank) | 0.0.0.0 (leave blank) |
| DNS Server | 0.0.0.0 (leave blank) | 0.0.0.0 (leave blank) | 0.0.0.0 (leave blank) |

### Step 1: Place the devices

The device box is at the **bottom-left** of the PT window. Its top row is the category, the row under it is the sub-type, and the actual models appear in the box to the right. Drag a model onto the white workspace.

| Device | Where to click | Model to drag |
|---|---|---|
| Switch | **Network Devices** → **Switches** | **2960** (shows as 2960-24TT) |
| 3 PCs | **End Devices** → **End Devices** | **PC** (PC-PT), drag it 3 times |

PT names them Switch0, PC0, PC1, PC2 by itself. Keep those names.

### Step 2: Connect the cables (Step-1 in the class PDF)

1. In the bottom-left box click **Connections** (the orange lightning bolt icon).
2. Pick **Copper Straight-Through** (the plain solid black line).
3. Click **PC0** → a small menu of ports pops up → choose **FastEthernet0**.
4. Click **Switch0** → choose **FastEthernet0/1**.
5. Repeat for PC1 → Fa0/2 and PC2 → Fa0/3. (Pick the cable again each time.)

**Link lights:** each cable has a small triangle at each end.
- **Green** = link is up. Good.
- **Orange** = the switch port is still starting up (the switch checks for loops for about 30 seconds). Wait, or click **Fast Forward Time** (bottom bar, next to the clock) a few times.
- **Red** = wrong cable or port is off. Delete the cable and redo it with Copper Straight-Through.

📸 Screenshot the topology with all lights green (like the picture above).

### Step 3: Give each PC an IP (Step-2 in the class PDF)

1. Click **PC0** → **Desktop** tab → **IP Configuration**.
2. Keep **Static** selected.
3. IPv4 Address: `192.168.1.1`. Click in the Subnet Mask box: PT fills `255.255.255.0` by itself.
4. Leave **Default Gateway** and **DNS Server** empty (same as 0.0.0.0). There is no router and no DNS server here.
5. Close the window (it saves by itself).
6. Do the same on **PC1** with `192.168.1.2` and **PC2** with `192.168.1.3`.

### Step 4: Ping to check the connection (Step-3 in the class PDF)

1. Click **PC0** → **Desktop** → **Command Prompt**.
2. Type `ping 192.168.1.2` and press Enter.
3. Then type `ping 192.168.1.3`.

![PC0 pinging 192.168.1.2 and 192.168.1.3: 4 replies each, TTL=128](images/02-ping-from-pc0.png)

Expected: `Reply from 192.168.1.2: bytes=32 time<1ms TTL=128` four times, then `Packets: Sent = 4, Received = 4, Lost = 0 (0% loss)`. Same for 192.168.1.3. If the very first line says `Request timed out`, that is ARP finding the MAC: just run the ping again.

📸 Screenshot both pings in one window.

### Step 5: Simulation mode (Step-4 in the class PDF)

This shows the packet moving step by step.

1. Bottom-right corner: click **Simulation** (next to **Realtime**). The Simulation Panel opens on the right.
2. Click the **Add Simple PDU** icon (a closed envelope, in the toolbar near the top of the window).
3. Click **PC0** (source), then click **PC2** (destination). An envelope appears on PC0 and a row appears in the PDU list at the bottom.
4. In the Simulation Panel, under **Play Controls**, click **Play** (or click the "next" arrow to go one step at a time).
5. Watch the envelope go PC0 → Switch0 → PC2, and the reply come back PC2 → Switch0 → PC0.

![Simulation mode: ICMP PDU from PC0 to PC2, event list and Successful status](images/03-simulation-mode.png)

What you should see:
- **Event List** (right side): rows with Last Device PC0, Switch0, PC2, Switch0, with times like 0.001, 0.002, 0.003, 0.004.
- **PDU list** (bottom): `Last Status: Successful`, Source PC0, Destination PC2, Type **ICMP**.
- The **Event List Filters** line lists many protocols. To see only ping, click **Edit Filters** and keep only **ICMP** (optional).

📸 Screenshot this whole window. Then click **Realtime** to go back to normal mode.

### Step 6: Network commands on the real Windows PC (Commands section of the class PDF)

These run on the **real lab PC**, not inside Packet Tracer. Open it with **Start → type `cmd` → Enter**. Type each command and press Enter. Take one 📸 per command.

| # | Type this | What the output should look like |
|---|---|---|
| 1 | `ping google.com` | `Pinging google.com [address] with 32 bytes of data:` then 4 `Reply from ...` lines with a time like `time=31ms`, then `Sent = 4, Received = 4, Lost = 0`. If the address is IPv6 (has colons), the reply lines show no TTL. That's normal. |
| 2 | `pathping google.com` | First a hop list (`Tracing route to google.com ... over a maximum of 30 hops`), then `Computing statistics for N seconds...`, then a table with `Hop`, `RTT`, `Lost/Sent = Pct` and `Address`, then `Trace complete.` **Takes 30 seconds to a few minutes. Don't close it.** |
| 3 | `ipconfig` | `Windows IP Configuration`, then one block per adapter. Unused ones say `Media disconnected`. The active one (Ethernet or Wi-Fi) shows `IPv4 Address`, `Subnet Mask`, `Default Gateway`. |
| 4 | `arp -a` | `Interface: <your IP> --- 0x..`, then a table: `Internet Address`, `Physical Address` (MAC), `Type`. The gateway shows as **dynamic**. Lines like 224.0.0.x, 239.255.255.250, 255.255.255.255 are **static** (multicast and broadcast). |
| 5 | `netstat` | `Active Connections`, then columns `Proto`, `Local Address`, `Foreign Address`, `State` (mostly ESTABLISHED). Can be slow and long. Ctrl+C to stop. `netstat -n` is faster. |
| 6 | `nbtstat -n` | For each adapter: `Node IpAddress: [..] Scope Id: []`, then a `NetBIOS Local Name Table` with Name (your PC name, WORKGROUP), Type `<00>`/`<20>`, `UNIQUE`/`GROUP`, Status `Registered`. Unused adapters say `No names in cache`. |
| 7 | `nslookup google.com` | `Server:` and `Address:` (your DNS server), then `Non-authoritative answer:`, `Name: google.com`, `Addresses:` (one IPv6 and one IPv4). |
| 8 | `route print` | `Interface List`, then `IPv4 Route Table` with columns `Network Destination`, `Netmask`, `Gateway`, `Interface`, `Metric`. The line `0.0.0.0  0.0.0.0  <gateway IP>` is the **default route**. Then `Persistent Routes: None` and an IPv6 table. |
| 9 | `tracert google.com` | `Tracing route to google.com [...] over a maximum of 30 hops:`, then one line per hop with 3 times. Some hops show `*  *  *  Request timed out.` (that router doesn't answer, it's fine). Ends with `Trace complete.` |
| 10 | `nmap 192.168.1.1` | `Starting Nmap ...`, `Nmap scan report for 192.168.1.1`, `Host is up (..s latency).`, then either a `PORT STATE SERVICE` list or `All 1000 scanned ports ... are filtered`, then `Nmap done: 1 IP address (1 host up) scanned in N seconds`. |

**About nmap 192.168.1.1:** in the class solution 192.168.1.1 was the **default gateway of the real PC** (the Wi-Fi router), not the PT PC. Packet Tracer PCs are not real, so nmap can't see them. In the lab, run `ipconfig` first and scan your own **Default Gateway** IP. If it says `'nmap' is not recognized`, nmap is not installed: say so and explain what it does (section 8).

If the internet is blocked in the lab, use the gateway IP from `ipconfig` instead of `google.com`.

**Mac only as a backup** (if no Windows PC): `ifconfig en0`, `ping -c 4 google.com`, `traceroute google.com`, `netstat -rn` (instead of route print), `arp -a`, `nslookup google.com`. There is no `pathping` or `nbtstat` on Mac: say "Windows only".

**Keyboard hints (Windows first):**

| Task | Windows | Mac |
|---|---|---|
| Stop a long command (netstat, tracert) | Ctrl+C | Ctrl+C |
| Paste in cmd | Ctrl+V or right-click | Cmd+V |
| Screenshot | Win+Shift+S (then paste into Word/Paint) | Cmd+Shift+4 |
| Save the .pkt file | Ctrl+S | Cmd+S |

### Sample inputs (what to type and test)

| On | Type | Expected result |
|---|---|---|
| PT PC0 → Command Prompt | `ipconfig` | IPv4 192.168.1.1, mask 255.255.255.0, gateway 0.0.0.0 |
| PT PC0 | `ping 192.168.1.2` | 4 replies, TTL=128 |
| PT PC0 | `ping 192.168.1.3` | 4 replies, TTL=128 |
| PT PC0 (after the pings) | `arp -a` | should list 192.168.1.2 and 192.168.1.3 with their MACs, type dynamic |
| PT Simulation | Simple PDU PC0 → PC2 | Last Status **Successful**, type ICMP |
| Real Windows PC | the 10 commands in Step 6 | outputs as described in the table |

### What to say to the examiner

> "I made one LAN, 192.168.1.0/24. PC0, PC1 and PC2 are connected to a 2960 switch with copper straight-through cables, because a PC and a switch are different kinds of devices. I gave each PC a unique IP, .1, .2 and .3, with mask 255.255.255.0. I left the gateway empty because there is no router and nobody leaves the LAN. PC0 can ping PC1 and PC2 with TTL 128, which shows there is no router in between. In Simulation mode I sent an ICMP packet from PC0 to PC2 and saw it go through the switch and come back, and the status was Successful. Then I ran the network commands on the real Windows PC, because pathping, nbtstat, route and nmap are not in Packet Tracer."

### If something goes wrong

| Problem | Fix |
|---|---|
| Link lights stay orange | Switch port is still starting. Wait about 30 seconds or click Fast Forward Time. |
| Link is red | Wrong cable or wrong port. Delete it (Delete tool or select + Del) and use Copper Straight-Through. |
| First ping "Request timed out" | ARP is finding the MAC. Ping again. |
| Ping fails completely | Typo in IP or mask, or two PCs with the same IP. Run `ipconfig` on both. |
| PT says the mask is invalid / empty | Click inside the mask box so it auto-fills 255.255.255.0. |
| Can't find Add Simple PDU | It's the closed envelope icon in the toolbar (top of the window in newer versions, right-side toolbar in older ones). Hover over envelope icons to see the name. |
| Simulation shows nothing moving | Press Play in the Simulation Panel, or the "next" arrow to step. Click Reset Simulation and try again. |
| `pathping` / `nbtstat` / `route` say "Invalid Command" | You're in PT's command prompt. Run them in the real Windows cmd. |
| `ping google.com` fails on lab PC | Internet blocked. Ping the gateway IP from `ipconfig`. |
| `pathping` / `tracert` look stuck | They are slow, not stuck. pathping can take a few minutes. |
| `netstat` scrolls forever | Ctrl+C. Use `netstat -n` (faster, no name lookups). |
| `'nmap' is not recognized` | Not installed. Check the Start menu for Zenmap. If not there, explain what nmap does. |
| PT asks to log in to Cisco NetAcad | Use "Guest login" / skip if offered, or log in with your NetAcad account. Ask the lab assistant if neither works. |

### Only if the examiner asks: add a wireless laptop (access point)

The aim mentions wireless, so be ready. This adds to the same LAN. The class solution does not include it.

1. **Network Devices → Wireless Devices** → drag **AccessPoint-PT** (AccessPoint0).
2. **End Devices → End Devices** → drag **Laptop** (Laptop0).
3. Cable: Copper Straight-Through from AccessPoint0 **Port 0** to Switch0 **FastEthernet0/4**.
4. **Install the wireless card (the "LAN card" part of the aim):** Laptop0 → **Physical** tab → click the **power button** on the laptop picture to turn it off → drag the existing card **PT-LAPTOP-NM-1CFE** (bottom of the laptop) back into the Modules list → drag **WPC300N** into the empty slot → power on again. 📸
5. AccessPoint0 → **Config** → **Port 1** (radio side): SSID `LAB-WIFI`, Authentication **WPA2-PSK**, PSK Pass Phrase `cnlab1234`, Encryption **AES**. 📸
6. Laptop0 → **Config** → **Wireless0**: same SSID `LAB-WIFI`, **WPA2-PSK**, `cnlab1234`, **AES**. Under IP Configuration choose **Static**: `192.168.1.4`, mask `255.255.255.0`, gateway blank.
7. After a few seconds, dashed radio waves appear between the AP and the laptop. 📸
8. Test: PC0 → `ping 192.168.1.4`. Replies, TTL=128 (times are a bit slower than wired). Laptop0 → `ping 192.168.1.1` also works.

If the laptop doesn't join: SSID or key typed differently (case-sensitive), or AES vs TKIP mismatch. Check both screens.

### Only if the examiner asks: use a hub instead of a switch

Use **Network Devices → Hubs → Hub-PT** instead of the 2960. Same straight-through cables, same IPs, ping works the same. To show the difference, go to **Simulation**, send a Simple PDU PC0 → PC2 and press Play: the **hub copies the packet to every PC** (PC1 drops it), while the **switch sends it only to PC2** (once it has learned the MACs).

---

## 3. Important points / likely questions for this practical

- **Why straight-through cables?** Because a PC and a switch are **different kinds of devices**. A switch already swaps the send and receive wires inside itself, so a plain straight cable works. Crossover is only for two devices of the same kind, like PC to PC or switch to switch.
- **Why is the gateway 0.0.0.0 (blank)?** All three PCs are **in the same network, 192.168.1.x**. A gateway is the router you send to when you want to reach a different network, and here nobody needs to leave.
- **Why TTL=128?** TTL is a counter in each packet that every router reduces by 1. **Windows PCs start it at 128**, and we got 128 back, so **no router was in between**.
- **Why did the first ping maybe time out?** Before sending, PC0 had to find the other PC's MAC address using **ARP** ("who has this IP?"). That takes a moment, so the first ping can run out of time. The next ones work.
- **What did Simulation mode show?** The ping packet is an **ICMP** message. It went **PC0 → Switch0 → PC2**, and the reply came back the same way. Status was **Successful**.
- **Hub vs switch?** A **hub copies every packet to all ports**. A **switch learns which PC is on which port** (by MAC address) and sends the packet only to that port, which is faster and more private.
- **ping vs tracert vs pathping?** **ping** checks if one host replies. **tracert** lists every router on the way. **pathping** lists the routers and also shows **how many packets were lost at each one**.
- **Which commands can't run in PT?** **pathping, nbtstat, route and nmap** are not in Packet Tracer's small command prompt. That's why we ran the commands on the **real Windows PC**.
- **Why does `arp -a` show the gateway as dynamic and others as static?** The gateway was **learned automatically by ARP** (dynamic). The 224.x and 255.255.255.255 entries are **fixed multicast and broadcast addresses** (static).

---

## 4. The idea in plain English

Imagine a small lab room with three desktops. You want all three to talk to each other.

Each desktop has a LAN card (a NIC). You plug a cable from each card into a switch, and the switch becomes the meeting point. Being on the same cable is not enough to talk: each PC also needs a unique address in the same network. So we give them 192.168.1.1, .2 and .3, all with mask 255.255.255.0.

Now PC0 can say "who has 192.168.1.3?" (ARP), learn PC2's MAC, and send it a ping. If the reply comes back, the whole chain (NIC, cable, switch, IP addressing) works. Simulation mode lets you watch that ping travel hop by hop.

The second half of the experiment is about the tools a network engineer uses on a real computer: `ipconfig` to see my own address, `ping` to test reachability, `arp -a` to see who I've talked to, `tracert` to see the path, `nslookup` to test DNS, `netstat` to see my connections, `route print` to see my routing table, `nbtstat` for Windows names, `pathping` for per-hop loss, and `nmap` to find open ports.

```
                 192.168.1.0 /24   (one LAN, no router)

   PC0 (.1)            PC1 (.2)            PC2 (.3)
      | Fa0               | Fa0               | Fa0
      | straight-through  | straight-through  | straight-through
      |                   |                   |
    Fa0/1               Fa0/2               Fa0/3
   +-------------------------------------------------+
   |             Switch0 (2960-24TT)                 |
   +-------------------------------------------------+

   Gateway: 0.0.0.0 (none)     DNS: 0.0.0.0 (none)
```

---

## 5. Theory you need

**LAN card (NIC).** The Network Interface Card is the hardware that puts data on the wire or air. It has a fixed 48-bit MAC address. "Installing a LAN card" on a real PC means: switch off, open the case, insert the card, boot, install the driver, check Device Manager → Network adapters. In Packet Tracer the same thing happens in the **Physical** tab: power off, drag a module in or out, power on. PC-PT already has an Ethernet card (FastEthernet0), so for our 3 PCs nothing needs to be added.

**Hub vs switch.** A hub is a dumb repeater (Layer 1). Everything that comes in on one port is copied out of every other port, so all PCs share one collision domain. A switch (Layer 2) learns which MAC is on which port (the MAC address table) and forwards a frame only to the destination's port. Each switch port is its own collision domain. Both keep everything in **one broadcast domain**. Only a router splits broadcast domains.

**Access point.** A Layer 2 bridge between Wi-Fi and the wired LAN. It announces an **SSID** (network name). With **WPA2-PSK** every client must know the same password; WPA2 uses AES encryption. A "wireless router" (like WRT300N) is a router + switch + AP + DHCP server in one box.

**IP addressing.** Every host needs a unique IP in the same network with the same mask. Here the mask 255.255.255.0 means the first three numbers (192.168.1) are the network part and must match. The last number (1, 2, 3) is the host part and must be different. Two PCs with the same IP give an "IP address conflict".

**ping.** Sends an ICMP Echo Request and waits for an Echo Reply. The first ping in a fresh network may lose its first reply because ARP has to find the MAC first.

**Simulation mode.** Packet Tracer normally runs in Realtime. In Simulation mode time stops and you move it forward yourself, so you can watch each packet (PDU) go device by device. The Event List shows each step and the protocol (ICMP for ping, ARP for MAC lookup).

**Cables.**

| Cable | Wiring | Use between | Rule |
|---|---|---|---|
| Straight-through | T568B on both ends (or A-A) | PC ↔ switch, switch ↔ router, PC ↔ hub, AP ↔ switch | **unlike** devices |
| Crossover | T568A on one end, T568B on the other | PC ↔ PC, switch ↔ switch, router ↔ router, **PC ↔ router** | **like** devices |
| Rollover (console) | pins fully reversed (1↔8, 2↔7 ...) | PC ↔ router/switch console port | for CLI access |

Why "like vs unlike": a PC and a router both send on pins 1,2 and receive on 3,6. Two of them face to face need the wires swapped. A switch already swaps inside, so PC ↔ switch uses a straight cable. Modern ports have **Auto-MDIX** and fix this by themselves, but the exam wants the rule.

**Colour order (pin 1 to 8), clip facing down, gold pins facing you:**

| Pin | T568A | T568B |
|---|---|---|
| 1 | White-Green | White-Orange |
| 2 | Green | Orange |
| 3 | White-Orange | White-Green |
| 4 | Blue | Blue |
| 5 | White-Blue | White-Blue |
| 6 | Orange | Green |
| 7 | White-Brown | White-Brown |
| 8 | Brown | Brown |

Memory trick: A and B only swap the **orange and green pairs**. Blue and brown never move.

**Crimping a cable (real lab, 6 steps):**
1. Strip about 2 to 3 cm of the outer jacket.
2. Untwist the four pairs and straighten them.
3. Arrange them in T568B order (or A for one end of a crossover).
4. Flatten them side by side and cut straight so about 1.2 cm sticks out.
5. Push them into the RJ-45 plug (clip down) until every wire touches the front.
6. Crimp firmly. Do the other end, then test with a LAN tester: straight shows 1-1, 2-2 ... 8-8.

---

## 6. Solution summary (IP plan)

| Device | Interface | IP address | Mask | Gateway | DNS | Connected to |
|---|---|---|---|---|---|---|
| PC0 | FastEthernet0 | 192.168.1.1 | 255.255.255.0 | 0.0.0.0 | 0.0.0.0 | Switch0 Fa0/1 |
| PC1 | FastEthernet0 | 192.168.1.2 | 255.255.255.0 | 0.0.0.0 | 0.0.0.0 | Switch0 Fa0/2 |
| PC2 | FastEthernet0 | 192.168.1.3 | 255.255.255.0 | 0.0.0.0 | 0.0.0.0 | Switch0 Fa0/3 |
| Switch0 | | no IP needed | | | | |
| (optional) AccessPoint0 | Port 0 | no IP needed | | | | Switch0 Fa0/4 |
| (optional) Laptop0 | Wireless0 | 192.168.1.4 | 255.255.255.0 | blank | blank | AP over Wi-Fi |

There is no CLI to type in 2A. The switch works out of the box. If you want to prove the switch learned the MACs, open Switch0 → **CLI** tab and type:

```
Switch> enable
Switch# show mac address-table
```

It should list the PCs' MACs on Fa0/1, Fa0/2, Fa0/3 (only the ones that have sent something recently, so ping first).

---

## 7. Verify

**On PT PC0 → Desktop → Command Prompt:**

```
C:\>ipconfig
```
Should look like: `IPv4 Address......: 192.168.1.1`, `Subnet Mask......: 255.255.255.0`, `Default Gateway......: 0.0.0.0`.

```
C:\>ping 192.168.1.2

Pinging 192.168.1.2 with 32 bytes of data:

Reply from 192.168.1.2: bytes=32 time<1ms TTL=128
Reply from 192.168.1.2: bytes=32 time<1ms TTL=128
Reply from 192.168.1.2: bytes=32 time<1ms TTL=128
Reply from 192.168.1.2: bytes=32 time<1ms TTL=128

Ping statistics for 192.168.1.2:
    Packets: Sent = 4, Received = 4, Lost = 0 (0% loss),
```

Same for `ping 192.168.1.3`. If the first line is `Request timed out`, that was ARP. Ping again.

**Simulation:** PDU list shows `Successful`, Source PC0, Destination PC2, Type ICMP.

**Success =** PC0 reaches PC1 and PC2, TTL=128 (no router in between), simulation status Successful, and all 10 commands ran on the real PC.

---

## 8. Network commands

**Where can you run what?** Packet Tracer's PC Command Prompt is a small simulation. It supports `ping`, `ipconfig`, `arp -a`, `tracert`, `netstat`, `nslookup` and a few more (type `help` to see). It does **not** support `pathping`, `nbtstat`, `route`, `nmap`. That's why the class ran all 10 on the real Windows PC.

### ping: is the host reachable?
- **Does:** sends ICMP Echo Requests and measures replies (reachable or not, time, loss, TTL).
- **Windows:** `ping google.com` sends 4. `ping -t ip` = never stops (Ctrl+C). `ping -n 10 ip` = 10 packets. `ping -4 google.com` = force IPv4 (then you also see TTL).
- **Mac:** `ping -c 4 google.com` (without `-c` it runs forever).
- **Output meaning:** `Reply from X: bytes=32 time=31ms TTL=...`. "Request timed out" = no reply in time. "Destination host unreachable" = no route or ARP failed. Starting TTL: Windows 128, Linux/Mac 64, Cisco 255.

### pathping: ping + tracert together (Windows only)
- **Does:** finds every hop like tracert, then pings each hop for a while and shows **packet loss per hop**. Tells you which router is dropping packets.
- **Windows:** `pathping google.com`, `pathping -n google.com` (no names, faster).
- **Output:** first a hop list, then `Computing statistics for N seconds...`, then a table with `Lost/Sent = Pct` for each hop. Slow: about 25 seconds per hop.

### ipconfig / ifconfig: what is my address?
- **Does:** shows the IP, mask, gateway (and with `/all`, MAC and DNS) of each network adapter.
- **Windows:** `ipconfig`, `ipconfig /all` (MAC = "Physical Address"), `ipconfig /release`, `/renew`, `/flushdns`.
- **Mac:** `ifconfig en0`. `inet` = IP, `ether` = MAC.

### arp: the IP → MAC list
- **Does:** shows the ARP table: which MAC belongs to which IP on my LAN.
- **Windows:** `arp -a` show; `arp -d *` clear (admin cmd).
- **Output:** Internet Address, Physical Address, Type (dynamic = learned, static = fixed). Only hosts on the **same LAN** appear. For a host in another network you only see the **gateway's** MAC.

### netstat: my connections and ports
- **Does:** lists TCP/UDP connections and listening ports.
- **Windows:** `netstat` (plain), `netstat -an` (all, numbers only), `netstat -ano` (also process ID), `netstat -r` (routing table, same as route print).
- **Output columns:** Proto, Local Address (my IP:port), Foreign Address (other side IP:port), State (LISTENING, ESTABLISHED, TIME_WAIT).

### nbtstat: NetBIOS names (Windows only)
- **Does:** shows NetBIOS names, which are the old Windows computer and workgroup names used for file sharing.
- **Windows:** `nbtstat -n` (my own names), `nbtstat -A <ip>` (another PC's names, capital A), `nbtstat -c` (name cache).
- **Output:** Name, type code (`<00>` = workstation, `<20>` = file sharing service), UNIQUE/GROUP, Registered.

### nslookup: ask DNS
- **Does:** asks a DNS server to turn a name into an IP (or the reverse).
- **Windows and Mac:** `nslookup google.com`, `nslookup google.com 8.8.8.8` (ask a specific server).
- **Output:** `Server:` / `Address:` = the DNS server that answered; `Name:` / `Addresses:` = the answer. "Non-authoritative answer" = it came from a cache, not from google's own DNS server.

### route: the routing table
- **Does:** shows which gateway the PC uses for each destination network; can add or delete routes.
- **Windows:** `route print`, `route add 10.0.0.0 mask 255.0.0.0 192.168.1.1` (admin cmd).
- **Mac:** `netstat -rn`.
- **Output:** the line `0.0.0.0  0.0.0.0  <gateway>` is the **default route**. Lower Metric is preferred.

### tracert / traceroute: which routers are on the path?
- **Does:** lists each router (hop) to the destination. It sends packets with TTL 1, 2, 3...; each router where TTL hits 0 sends back "Time Exceeded" and so reveals itself.
- **Windows:** `tracert google.com`, `tracert -d google.com` (no names, faster).
- **Mac:** `traceroute google.com`.
- **Output:** one line per hop with 3 times. `* * * Request timed out.` = that hop didn't answer (often a firewall), not a failure.

### nmap: what is open on a host?
- **Does:** network scanner. Finds which hosts are up and which ports are open. Not built into Windows; install from nmap.org (comes with the Zenmap GUI). **Only scan your own or the lab network.**
- **Commands:** `nmap 192.168.1.1` (1000 common ports of one host), `nmap -sn 192.168.1.0/24` (only find which hosts are up), `nmap -p 80,443 ip` (specific ports).
- **Output:** `Host is up`, then a `PORT STATE SERVICE` list. `open` = a program is listening, `closed` = reachable but nothing listening, `filtered` = a firewall blocked the probe. "All 1000 scanned ports are filtered" means the firewall blocked everything.

---

## 9. Viva questions

1. **What IPs did you use and why?** **192.168.1.1, .2 and .3 with mask 255.255.255.0.** They are all in the same network, 192.168.1.0, and each one is unique.
2. **Why is the default gateway 0.0.0.0?** Because **there is no router and all PCs are in the same network**. A gateway is only needed to reach another network.
3. **What is a NIC?** It is the **network card that connects a computer to the network**. It has a fixed hardware address called the **MAC address**.
4. **Hub vs switch?** A **hub copies every packet to every port**. A **switch learns which MAC is on which port and sends only to that port**, so it's faster and more private.
5. **Straight-through vs crossover?** **Straight-through for different devices** (PC to switch). **Crossover for the same kind of device** (PC to PC, switch to switch).
6. **T568A vs T568B?** Two colour orders for the wires. **Only the orange and green pairs are swapped.**
7. **What protocol does ping use?** **ICMP.** It sends an **Echo Request** and waits for an **Echo Reply**.
8. **What does TTL=128 tell you?** Windows starts TTL at 128 and **each router takes 1 off**. We got 128, so **no router was in between**.
9. **Why might the first ping time out?** The PC first has to **find the other PC's MAC using ARP**. That delay can make the first ping time out.
10. **What is Simulation mode in Packet Tracer?** It **stops time so you can watch each packet move** device by device. We sent an ICMP PDU from PC0 to PC2 and saw it go through the switch.
11. **What is a PDU?** **Protocol Data Unit**, which simply means **one packet or message**. In PT, a "Simple PDU" is one ping.
12. **Why can't some commands run in Packet Tracer?** PT's command prompt is a **small simulation that only knows a few commands**. pathping, nbtstat, route and nmap are not there, so we used the **real Windows PC**.
13. **ping vs pathping?** ping checks **one destination**. pathping checks **every router on the way and shows packet loss at each one**.
14. **How does tracert work?** It sends packets with **TTL 1, then 2, then 3**. Each router where TTL runs out **sends back an error and so shows itself**.
15. **What does `arp -a` show?** The **list of IP addresses and their MAC addresses** that my PC has talked to recently on my LAN.
16. **What does `ipconfig` show?** My PC's **IP address, subnet mask and default gateway** for each network adapter.
17. **What does `netstat` show?** My PC's **active connections**: my IP and port, the other side's IP and port, and the **state**, like ESTABLISHED.
18. **What is nbtstat used for?** It shows **NetBIOS names**, which are **Windows computer names used for file sharing**. `nbtstat -n` shows my own.
19. **What does nslookup do?** It **asks the DNS server for the IP of a name**, like google.com. "Non-authoritative" means **the answer came from a cache**.
20. **What does `route print` show?** The **routing table**. The line with **0.0.0.0 is the default route**, which points at the gateway.
21. **What does nmap do?** It **scans a host to see which ports are open**. We scanned 192.168.1.1, our real gateway.
22. **Why doesn't the switch need an IP?** A switch **forwards using MAC addresses, not IPs**. It needs an IP only if you want to **log in to it remotely**.
23. **What is an SSID and why WPA2?** The SSID is **the Wi-Fi network's name**. **WPA2 with AES is strong security**, while the old WEP can be broken in minutes.
