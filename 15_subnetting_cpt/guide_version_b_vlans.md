# Experiment 15 (Version B): 4 subnets with VLANs and router-on-a-stick

> The simpler class version (2 subnets, 2 switches) is in [README.md](README.md). Both are correct.

**Contents**
1. Aim
2. How to perform the practical
3. Important points / likely questions
4. The idea in plain English
5. Theory you need
6. Solution
7. Verify
8. Viva questions

---

## 1. Aim

Implement Subnetting and Test IP Addressing Schemes using a packet tracer tool.

---

## 2. How to perform the practical

**Tools:** Cisco Packet Tracer, plus paper for the subnet table.
**Devices needed:** 1 router (2911), 1 switch (2960), 5 PCs.

Menu and device names below may differ slightly by PT version. Hover over an icon in the bottom-left box to see its name.

### Step 0: Write the subnet table on paper first (2 minutes)

192.168.1.0/24 into 4 subnets → borrow 2 bits → **/26 = 255.255.255.192**, block size 64, 62 hosts each.

| Lab | VLAN | Network | Gateway (first host) | Last host | Broadcast |
|---|---|---|---|---|---|
| A | 10 | 192.168.1.0 | 192.168.1.1 | 192.168.1.62 | 192.168.1.63 |
| B | 20 | 192.168.1.64 | 192.168.1.65 | 192.168.1.126 | 192.168.1.127 |
| C | 30 | 192.168.1.128 | 192.168.1.129 | 192.168.1.190 | 192.168.1.191 |
| D | 40 | 192.168.1.192 | 192.168.1.193 | 192.168.1.254 | 192.168.1.255 |

If the examiner gives a different network, use the recipe in section 5.1 and change the numbers below to match.

### Step 1: Place the devices

Bottom-left device box: top row = category, bottom row = sub-type, models appear in the box to the right.

| Device | Picker path | Model to drag | Rename to |
|---|---|---|---|
| Router | Network Devices → Routers | **2911** | R1 |
| Switch | Network Devices → Switches | **2960** (2960-24TT) | SW1 |
| 5 PCs | End Devices → End Devices | **PC** (PC-PT) | PC-A1, PC-A2, PC-B1, PC-C1, PC-D1 |

### Step 2: Cables

**Connections** (⚡) → **Copper Straight-Through** for every cable.

| From | Port | To | Port |
|---|---|---|---|
| SW1 | GigabitEthernet0/1 | R1 | GigabitEthernet0/0 |
| PC-A1 | FastEthernet0 | SW1 | FastEthernet0/1 |
| PC-A2 | FastEthernet0 | SW1 | FastEthernet0/2 |
| PC-B1 | FastEthernet0 | SW1 | FastEthernet0/6 |
| PC-C1 | FastEthernet0 | SW1 | FastEthernet0/11 |
| PC-D1 | FastEthernet0 | SW1 | FastEthernet0/16 |

One cable to the router carries all four labs (router-on-a-stick). It stays red until R1 is configured.

### Step 3: IP addresses on the PCs

Click the PC → **Desktop** → **IP Configuration** → **Static**. **Type the mask yourself**: PT auto-fills 255.255.255.0, which is wrong here.

| PC | IP address | Subnet mask | Default gateway |
|---|---|---|---|
| PC-A1 | 192.168.1.2 | 255.255.255.192 | 192.168.1.1 |
| PC-A2 | 192.168.1.3 | 255.255.255.192 | 192.168.1.1 |
| PC-B1 | 192.168.1.66 | 255.255.255.192 | 192.168.1.65 |
| PC-C1 | 192.168.1.130 | 255.255.255.192 | 192.168.1.129 |
| PC-D1 | 192.168.1.194 | 255.255.255.192 | 192.168.1.193 |

### How to enter commands on the switch and router

1. Click the device → **CLI** tab.
2. If you see `Would you like to enter the initial configuration dialog? [yes/no]:`, type `no` and press Enter. Press Enter again to get the `>` prompt.
3. Copy the block for that device, click in the CLI window and paste: **Ctrl+V on the Windows lab PC** (or right-click → Paste); Cmd+V on Mac. Press **Enter** once at the end so the last line runs.
4. If paste doesn't work, type it. Short forms: `int g0/0.10`, `enc dot 10`, `sw mo acc`, `sw acc vl 10`, `sw mo tr`.
5. If the CLI gets stuck, press **Ctrl+Shift+6** (same on Windows and Mac).
6. Screenshots: **Win+Shift+S** on Windows (Mac: Cmd+Shift+4). Save the .pkt often with **Ctrl+S** (Mac: Cmd+S).

These are the same configs as section 6, with the `!` comments removed so they paste cleanly. `write memory` at the end saves the config (same as `copy running-config startup-config`, without the extra prompt).

### Step 4: Configure SW1 (VLANs, port ranges, trunk)

```
enable
configure terminal
hostname SW1
no ip domain-lookup
vlan 10
 name LAB-A
vlan 20
 name LAB-B
vlan 30
 name LAB-C
vlan 40
 name LAB-D
 exit
interface range fastEthernet0/1 - 5
 switchport mode access
 switchport access vlan 10
 exit
interface range fastEthernet0/6 - 10
 switchport mode access
 switchport access vlan 20
 exit
interface range fastEthernet0/11 - 15
 switchport mode access
 switchport access vlan 30
 exit
interface range fastEthernet0/16 - 20
 switchport mode access
 switchport access vlan 40
 exit
interface gigabitEthernet0/1
 switchport mode trunk
 end
write memory
```

### Step 5: Configure R1 (sub-interfaces)

R1 → CLI → `no` at the dialog → paste:

```
enable
configure terminal
hostname R1
no ip domain-lookup
interface gigabitEthernet0/0
 no ip address
 no shutdown
 exit
interface gigabitEthernet0/0.10
 encapsulation dot1Q 10
 ip address 192.168.1.1 255.255.255.192
 exit
interface gigabitEthernet0/0.20
 encapsulation dot1Q 20
 ip address 192.168.1.65 255.255.255.192
 exit
interface gigabitEthernet0/0.30
 encapsulation dot1Q 30
 ip address 192.168.1.129 255.255.255.192
 exit
interface gigabitEthernet0/0.40
 encapsulation dot1Q 40
 ip address 192.168.1.193 255.255.255.192
 end
write memory
```

On each sub-interface `encapsulation dot1Q` must come **before** `ip address` (the block already has this order). The link to the router turns green.

If the examiner says "no VLANs", use Plan B in section 6.5.

### Sample inputs (what to test)

Connectivity, from **PC-A1** → Desktop → Command Prompt:

| Type | What it tests | Expected result |
|---|---|---|
| `ping 192.168.1.3` | PC-A2, same subnet | replies, **TTL=128** (no router) |
| `ping 192.168.1.1` | own gateway | replies, TTL=255 |
| `ping 192.168.1.66` | PC-B1, Lab B | replies, **TTL=127** (first may time out: ARP) |
| `ping 192.168.1.130` | PC-C1, Lab C | replies, TTL=127 |
| `ping 192.168.1.194` | PC-D1, Lab D | replies, TTL=127 |
| `tracert 192.168.1.194` | path to Lab D | 2 hops: 192.168.1.1, then 192.168.1.194 |
| `ping 192.168.1.63` | Lab A broadcast | replies from devices in Lab A only (PT behaviour) |

On the devices (`#` prompt):

| On | Type | Expected result |
|---|---|---|
| R1 | `show ip interface brief` | Gi0/0 and Gi0/0.10, .20, .30, .40 all **up / up** |
| R1 | `show ip route` | four C lines: 192.168.1.0/26, .64/26, .128/26, .192/26 |
| SW1 | `show vlan brief` | VLANs 10, 20, 30, 40 with their port ranges |
| SW1 | `show interfaces trunk` | Gi0/1 trunking, 802.1q, VLANs 1,10,20,30,40 active |

Break-it tests (do one, note the result, **restore**, then the next):

| # | Change | Then type | Expected |
|---|---|---|---|
| 1 | PC-B1 mask → 255.255.255.0 | on PC-B1: `ping 192.168.1.2` | **fails** (thinks .2 is local, ARPs inside VLAN 20) |
| 2 | PC-A2 IP → 192.168.1.40, mask → 255.255.255.224 | on PC-A2: `ping 192.168.1.2` | fails (gateway .1 is outside its /27) |
| 3 | PC-A1 gateway → 192.168.1.65 | on PC-A1: `ping 192.168.1.3`, then `ping 192.168.1.66` | same subnet **works**, other subnet **fails** |
| 4 | PC-D1 IP → 192.168.1.192 (or .255) | (try to apply the IP) | PT shows an error, or pings fail: network/broadcast can't be a host |
| 5 | PC-C1 IP → 192.168.1.70, gateway stays .129 | on PC-C1: `ping 192.168.1.129` | fails: IP and VLAN/gateway don't match |
| 6 | none | on PC-A1: `ping 192.168.1.127` (Lab B broadcast) | timeouts or only the router replies: router doesn't forward broadcasts |

### Step 6: Verify

1. R1# `show ip interface brief`. 📸 All sub-interfaces up/up with the four gateway IPs.
2. R1# `show ip route`. 📸 Four /26 networks: the subnet table, live in the router.
3. SW1# `show vlan brief`. 📸 Port ranges in VLANs 10 to 40.
4. SW1# `show interfaces trunk`. 📸 Gi0/1 trunking.
5. PC-A1 → `ping 192.168.1.3` then `ping 192.168.1.194`. 📸 TTL=128 vs TTL=127.
6. PC-A1 → `tracert 192.168.1.194`. 📸 2 hops.

### Step 7: Test the addressing scheme (break it on purpose)

Run the 6 break-it tests from the Sample inputs table. 📸 each failure. Restore the correct value after each test. Make a small table in your journal: Test, Change made, Command, Result, Reason. Full explanation of each test is in section 7.1.

### What to say to the examiner

> "I was given 192.168.1.0/24 and needed four subnets. 2 to the power 2 is 4, so I borrowed 2 bits: the mask became /26, 255.255.255.192, with block size 64 and 62 usable hosts per subnet. The networks are .0, .64, .128 and .192. Each lab is a VLAN on the switch, and the router uses router-on-a-stick: one trunk cable and one sub-interface per VLAN with `encapsulation dot1Q`, and its IP is the first host, which is the gateway. Ping inside a lab gives TTL 128; to another lab it gives TTL 127, so the router routed it. Then I tested the scheme by breaking it: a wrong mask makes the PC think a remote host is local, a wrong gateway means local works but remote fails, and network or broadcast addresses can't be given to a host."

### If something goes wrong

| Problem | Fix |
|---|---|
| Nothing works across subnets, Gi0/0 shows admin down | Forgot `no shutdown` on physical Gi0/0. `int g0/0`, `no shutdown`. |
| `% Configuring IP routing on a LAN subinterface is only allowed if...` | `ip address` typed before `encapsulation dot1Q`. Do encapsulation first. |
| One lab can't reach anything | Its ports in the wrong VLAN, or VLAN number ≠ dot1Q number. `show vlan brief` and compare with the router. |
| Same-lab works, all other labs fail | SW1 Gi0/1 not a trunk. `switchport mode trunk`. |
| Pings fail right after typing IPs | Mask auto-filled as 255.255.255.0. Change to 255.255.255.192. |
| Ping to gateway fails | Gateway typo, or gateway not in the PC's subnet. Gateway = first host of that subnet. |
| First ping times out | ARP. Ping again. |
| CLI freezes on "Translating..." | Typo treated as hostname. Ctrl+Shift+6. `no ip domain-lookup` prevents it. |
| Setup dialog on router | Fresh router. Type `no`. |
| A break-it test still "works" | You didn't change the value, or forgot to restore the previous test. Check `ipconfig`. |
| Pasted block ran only partly / drops lines | PT's CLI can't keep up with long pastes. Paste smaller chunks (one VLAN or one sub-interface at a time) with Ctrl+V (Mac: Cmd+V). Check with `show running-config`. |
| PT asks you to log in to Cisco NetAcad on startup | Use "Guest login" / skip if offered, or log in with your NetAcad account. Ask the lab assistant if neither works. |
| Need to do the subnet maths on the PC | Windows: Calculator → menu → **Programmer** mode shows binary (Mac: Calculator → View → Programmer). Writing it on paper is faster in the exam. |

Save the .pkt file at the end (File → Save, or Ctrl+S; Mac: Cmd+S).

---

## 3. Important points / likely questions for this practical

- **How many bits borrowed and why?** I borrowed **2 bits from the host part, because 2 bits give 2² = 4 combinations**, which means 4 subnets. One bit would give only 2.
- **New mask, block size, hosts?** The mask becomes **/26 = 255.255.255.192**. Each subnet has **64 addresses (the block size)**, and **62 can be given to PCs**.
- **Why subtract 2?** In every subnet, **the first address is the network's own name (network address) and the last is the broadcast address** (send to everyone). Neither can be given to a PC, so 64 − 2 = 62.
- **Network and broadcast of the subnet with 192.168.1.100/26?** Subnets go up in steps of 64: 0, 64, 128, 192. **100 falls in the one starting at 64**, so the **network is .64** and the **broadcast is .127** (one less than the next subnet, 128).
- **How does a PC decide local or remote?** It **applies its own mask to its own IP and to the destination IP** (a bit-by-bit AND) and compares the network parts. **Same = local**, so it finds the MAC with ARP and sends directly. **Different = remote**, so it sends to the gateway.
- **Wrong mask vs wrong gateway?** With a **wrong mask the PC makes the wrong local/remote decision**, so it may try to reach a remote PC directly and fail. With a **wrong gateway, PCs in the same subnet still work, but other subnets fail**.
- **What is router-on-a-stick?** It's when **one physical router port is split into several virtual ports (sub-interfaces), one per VLAN**, all over a single cable to the switch. Each sub-interface is the gateway of one VLAN.
- **What does `encapsulation dot1Q 10` mean?** It tells the sub-interface: **"handle frames that carry the VLAN 10 tag"**. dot1Q (802.1Q) is the standard for adding a small VLAN number tag to each frame on a trunk cable.
- **Why TTL 128 in a lab and 127 across labs?** TTL starts at 128 and **every router takes 1 off**. Inside a lab no router is crossed, so it stays 128. Across labs the packet goes through R1 once, so it becomes 127.
- **How many broadcast domains?** **Four, one per subnet (VLAN).** A broadcast domain is the area a "message to everyone" reaches, and routers don't pass broadcasts from one subnet to another.


---

## 4. The idea in plain English

The college gives your department one network, **192.168.1.0/24** (256 addresses), but you have four labs: A, B, C and D. If all four labs share one /24, every broadcast (ARP, DHCP...) from any PC is heard by every PC in all four labs, and anybody can reach anybody directly. You'd rather give each lab its own small network. So you **subnet**: you cut the /24 into four equal pieces of 64 addresses each, a /26 per lab.

Now each lab is a separate network, and separate networks need a **router** between them. A 2911 router has only three Gigabit ports, and we need four gateways. The neat trick is **router-on-a-stick**: one cable from the router to the switch, and that one physical port is split into four **sub-interfaces** (Gi0/0.10, .20, .30, .40), one per lab. On the switch, each lab's ports go into their own VLAN (10, 20, 30, 40), and the cable to the router is a **trunk** that carries all four VLANs, each frame tagged with its VLAN number (802.1Q). The router reads the tag, knows which lab the frame came from, routes it, and sends it back down the same cable tagged for the destination lab.

Once it works, we **test the addressing scheme** by breaking it on purpose: give a PC the wrong mask, the wrong gateway, try to use a network or broadcast address as a host, ping a broadcast address. Each failure teaches why the numbers in the subnet table matter.

```
                                 R1 (2911)
                        Gi0/0 (no IP, just "no shutdown")
                          |  Gi0/0.10  192.168.1.1   /26  (VLAN 10)
                          |  Gi0/0.20  192.168.1.65  /26  (VLAN 20)
                          |  Gi0/0.30  192.168.1.129 /26  (VLAN 30)
                          |  Gi0/0.40  192.168.1.193 /26  (VLAN 40)
                          |
                          |  ONE straight-through cable = TRUNK (all 4 VLANs, tagged)
                          |
                        Gi0/1
        +----------------------------------------------------+
        |                    SW1 (2960-24TT)                 |
        |  Fa0/1-5      Fa0/6-10      Fa0/11-15     Fa0/16-20 |
        |  VLAN 10      VLAN 20       VLAN 30       VLAN 40   |
        +----------------------------------------------------+
           |     |         |              |             |
         PC-A1 PC-A2     PC-B1          PC-C1         PC-D1
          .2    .3        .66            .130          .194
        Lab A (.0/26)   Lab B (.64/26) Lab C (.128/26) Lab D (.192/26)
```

---

## 5. Theory you need

### 5.1 The subnetting recipe (same method as notes/05-all-the-maths.md §4.3)

1. **Subnets needed → borrow s bits** where 2^s ≥ subnets.
2. **Hosts needed → keep h host bits** where 2^h − 2 ≥ hosts.
3. New prefix = default + s. Write the mask. **Block size = 2^h**. Subnets start at 0, block, 2×block...
4. **Subnet k** (counting from 0) starts at **k × block**. **j-th host** = subnet start + j. **Last host** = next subnet start − 2. **Broadcast** = next subnet start − 1.

Why −2 hosts: host bits all 0 = network address, host bits all 1 = broadcast address. Neither can be given to a PC.

### 5.2 Our problem: 192.168.1.0/24 into 4 subnets

- 4 subnets → 2^2 = 4 → **borrow s = 2 bits**.
- New prefix = 24 + 2 = **/26**. Host bits h = 32 − 26 = 6.
- Mask: last octet has 2 ones = 1100 0000 = 128 + 64 = **192** → **255.255.255.192**.
- **Block size = 2^6 = 64**. Usable hosts per subnet = 64 − 2 = **62**.
- Subnets start at 0, 64, 128, 192.

| Subnet | Network address | First host (gateway) | Last host | Broadcast | Mask | Usable |
|---|---|---|---|---|---|---|
| 0 (Lab A, VLAN 10) | 192.168.1.0 | 192.168.1.1 | 192.168.1.62 | 192.168.1.63 | 255.255.255.192 | 62 |
| 1 (Lab B, VLAN 20) | 192.168.1.64 | 192.168.1.65 | 192.168.1.126 | 192.168.1.127 | 255.255.255.192 | 62 |
| 2 (Lab C, VLAN 30) | 192.168.1.128 | 192.168.1.129 | 192.168.1.190 | 192.168.1.191 | 255.255.255.192 | 62 |
| 3 (Lab D, VLAN 40) | 192.168.1.192 | 192.168.1.193 | 192.168.1.254 | 192.168.1.255 | 255.255.255.192 | 62 |

Check: last host of subnet 1 = next start (128) − 2 = 126 ✓, broadcast = 128 − 1 = 127 ✓.

**Binary check (the AND method):** which subnet is 192.168.1.150 in? 150 = 1001 0110. AND with 1100 0000 → 1000 0000 = 128 → it's in subnet 2 (192.168.1.128/26). Faster: 150 rounded down to a multiple of 64 = 128.

**Wildcard for this mask** (if asked, e.g. for OSPF/ACL): 255 − 192 = 63 → 0.0.0.63.

### 5.3 Short VLSM example (unequal sizes)

Same 192.168.1.0/24 but the needs are: Lab A 100 hosts, Lab B 50, Lab C 20, plus one router-to-router link (2 hosts). **Recipe: sort biggest first, give each the smallest power-of-2 block that fits hosts + 2, place back-to-back.**

| Need | Hosts + 2 | Block | Prefix / mask | Network | Usable range | Broadcast |
|---|---|---|---|---|---|---|
| Lab A, 100 | 102 | 128 | /25 · 255.255.255.128 | 192.168.1.0 | .1 – .126 | .127 |
| Lab B, 50 | 52 | 64 | /26 · 255.255.255.192 | 192.168.1.128 | .129 – .190 | .191 |
| Lab C, 20 | 22 | 32 | /27 · 255.255.255.224 | 192.168.1.192 | .193 – .222 | .223 |
| Link, 2 | 4 | 4 | /30 · 255.255.255.252 | 192.168.1.224 | .225 – .226 | .227 |

Used 128 + 64 + 32 + 4 = 228 of 256; .228 to .255 is free for later. With equal /26 subnets (FLSM) Lab A's 100 hosts would not fit (max 62), so VLSM is what makes it possible. Prefix trick: block 2^k → prefix 32 − k.

### 5.4 Router-on-a-stick in two sentences

The switch port to the router is a **trunk** (carries many VLANs, each frame tagged with an 802.1Q VLAN ID). The router port has one **sub-interface per VLAN**; `encapsulation dot1Q <vlan>` tells it which tag belongs to that sub-interface, and the sub-interface's IP is that VLAN's gateway.

### 5.5 What a host does with its mask (needed for the "wrong mask" tests)

Before sending, a PC ANDs its own IP and the destination IP with **its own mask**. Same result → "local, ARP for it directly". Different → "remote, send to my gateway". A wrong mask makes the PC take the wrong decision.

---

## 6. Solution

### 6.1 IP plan

| Device | Interface / port | VLAN | IP | Mask | Gateway |
|---|---|---|---|---|---|
| R1 | Gi0/0 | (trunk) | none | | |
| R1 | Gi0/0.10 | 10 | 192.168.1.1 | 255.255.255.192 | |
| R1 | Gi0/0.20 | 20 | 192.168.1.65 | 255.255.255.192 | |
| R1 | Gi0/0.30 | 30 | 192.168.1.129 | 255.255.255.192 | |
| R1 | Gi0/0.40 | 40 | 192.168.1.193 | 255.255.255.192 | |
| SW1 | Gi0/1 → R1 Gi0/0 | trunk | | | |
| PC-A1 | SW1 Fa0/1 | 10 | 192.168.1.2 | 255.255.255.192 | 192.168.1.1 |
| PC-A2 | SW1 Fa0/2 | 10 | 192.168.1.3 | 255.255.255.192 | 192.168.1.1 |
| PC-B1 | SW1 Fa0/6 | 20 | 192.168.1.66 | 255.255.255.192 | 192.168.1.65 |
| PC-C1 | SW1 Fa0/11 | 30 | 192.168.1.130 | 255.255.255.192 | 192.168.1.129 |
| PC-D1 | SW1 Fa0/16 | 40 | 192.168.1.194 | 255.255.255.192 | 192.168.1.193 |

Five PCs is the minimum that shows everything (two in Lab A to test same-subnet traffic). Add more if you have time; any free port in the lab's port range works.

### 6.2 Build steps

1. Drag one **2911** (R1), one **2960** (SW1), five **PC**s. Rename them as in the table.
2. **Copper Straight-Through** for everything:
   - SW1 **Gi0/1** → R1 **Gi0/0**
   - PC-A1 → Fa0/1, PC-A2 → Fa0/2, PC-B1 → Fa0/6, PC-C1 → Fa0/11, PC-D1 → Fa0/16
3. Set each PC's IP, **mask 255.255.255.192** (type it! PT auto-fills 255.255.255.0 for 192.168.x, which is wrong here) and gateway.
4. R1 CLI: `no` to the setup dialog, paste the R1 block. SW1 CLI: paste the SW1 block.

### 6.3 SW1

```
enable
configure terminal
hostname SW1
no ip domain-lookup
vlan 10                                       ! create a VLAN per lab
 name LAB-A
vlan 20
 name LAB-B
vlan 30
 name LAB-C
vlan 40
 name LAB-D
 exit
interface range fastEthernet0/1 - 5           ! Lab A ports
 switchport mode access                       ! end-device port
 switchport access vlan 10                    ! belongs to VLAN 10
 exit
interface range fastEthernet0/6 - 10          ! Lab B ports
 switchport mode access
 switchport access vlan 20
 exit
interface range fastEthernet0/11 - 15         ! Lab C ports
 switchport mode access
 switchport access vlan 30
 exit
interface range fastEthernet0/16 - 20         ! Lab D ports
 switchport mode access
 switchport access vlan 40
 exit
interface gigabitEthernet0/1                  ! link to the router
 switchport mode trunk                        ! carry all VLANs, 802.1Q tagged
 end
copy running-config startup-config
```

### 6.4 R1

```
enable
configure terminal
hostname R1
no ip domain-lookup
interface gigabitEthernet0/0
 no ip address                                ! physical port gets no IP
 no shutdown                                  ! but must be up (sub-interfaces follow it)
 exit
interface gigabitEthernet0/0.10               ! sub-interface for Lab A
 encapsulation dot1Q 10                       ! frames tagged VLAN 10 belong here
 ip address 192.168.1.1 255.255.255.192       ! Lab A gateway (first host of subnet 0)
 exit
interface gigabitEthernet0/0.20               ! Lab B
 encapsulation dot1Q 20
 ip address 192.168.1.65 255.255.255.192
 exit
interface gigabitEthernet0/0.30               ! Lab C
 encapsulation dot1Q 30
 ip address 192.168.1.129 255.255.255.192
 exit
interface gigabitEthernet0/0.40               ! Lab D
 encapsulation dot1Q 40
 ip address 192.168.1.193 255.255.255.192
 end
copy running-config startup-config
```

`encapsulation dot1Q` must come **before** `ip address` on a sub-interface, otherwise IOS refuses the IP.

### 6.5 Plan B (if the examiner says "no VLANs, use physical ports")

The 2911 has three Gi ports, so put **three** of the four subnets on physical ports, one switch each, and keep subnet 3 as "reserved for future growth":

```
interface gigabitEthernet0/0
 ip address 192.168.1.1 255.255.255.192
 no shutdown
interface gigabitEthernet0/1
 ip address 192.168.1.65 255.255.255.192
 no shutdown
interface gigabitEthernet0/2
 ip address 192.168.1.129 255.255.255.192
 no shutdown
```

Switches need no config. Everything else (PC IPs, tests) is the same. Mention that all four can be used with router-on-a-stick or a second router.

---

## 7. Verify

**R1# show ip interface brief**
```
Interface              IP-Address      OK? Method Status                Protocol
GigabitEthernet0/0     unassigned      YES unset  up                    up
GigabitEthernet0/0.10  192.168.1.1     YES manual up                    up
GigabitEthernet0/0.20  192.168.1.65    YES manual up                    up
GigabitEthernet0/0.30  192.168.1.129   YES manual up                    up
GigabitEthernet0/0.40  192.168.1.193   YES manual up                    up
GigabitEthernet0/1     unassigned      YES unset  administratively down down
GigabitEthernet0/2     unassigned      YES unset  administratively down down
Vlan1                  unassigned      YES unset  administratively down down
```

**R1# show ip route**
```
     192.168.1.0/24 is variably subnetted, 8 subnets, 2 masks
C       192.168.1.0/26 is directly connected, GigabitEthernet0/0.10
L       192.168.1.1/32 is directly connected, GigabitEthernet0/0.10
C       192.168.1.64/26 is directly connected, GigabitEthernet0/0.20
L       192.168.1.65/32 is directly connected, GigabitEthernet0/0.20
C       192.168.1.128/26 is directly connected, GigabitEthernet0/0.30
L       192.168.1.129/32 is directly connected, GigabitEthernet0/0.30
C       192.168.1.192/26 is directly connected, GigabitEthernet0/0.40
L       192.168.1.193/32 is directly connected, GigabitEthernet0/0.40
```
Four /26 networks: the subnet table, live in the router.

**SW1# show vlan brief**
```
VLAN Name                             Status    Ports
---- -------------------------------- --------- -------------------------------
1    default                          active    Fa0/21, Fa0/22, Fa0/23, Fa0/24, Gi0/2
10   LAB-A                            active    Fa0/1, Fa0/2, Fa0/3, Fa0/4, Fa0/5
20   LAB-B                            active    Fa0/6, Fa0/7, Fa0/8, Fa0/9, Fa0/10
30   LAB-C                            active    Fa0/11, Fa0/12, Fa0/13, Fa0/14, Fa0/15
40   LAB-D                            active    Fa0/16, Fa0/17, Fa0/18, Fa0/19, Fa0/20
1002 fddi-default                     active
...
```
Gi0/1 is not listed under any VLAN because it is a trunk.

**SW1# show interfaces trunk**
```
Port        Mode         Encapsulation  Status        Native vlan
Gi0/1       on           802.1q         trunking      1

Port        Vlans allowed on trunk
Gi0/1       1-1005

Port        Vlans allowed and active in management domain
Gi0/1       1,10,20,30,40
...
```

**Connectivity tests (from PC-A1):**

| Test | Command | Expected |
|---|---|---|
| Same subnet | `ping 192.168.1.3` | Replies, **TTL=128** (no router) |
| Own gateway | `ping 192.168.1.1` | Replies, TTL=255 (router's own reply) |
| Other subnets | `ping 192.168.1.66`, `.130`, `.194` | Replies, **TTL=127** (one router) |
| Path | `tracert 192.168.1.194` | 2 hops: 192.168.1.1 then 192.168.1.194 |

```
C:\>tracert 192.168.1.194

Tracing route to 192.168.1.194 over a maximum of 30 hops:

  1   0 ms      0 ms      0 ms      192.168.1.1
  2   0 ms      0 ms      0 ms      192.168.1.194

Trace complete.
```
Even though the packet went down and up the same cable, it was routed (hop 1 = the Lab A gateway).

### 7.1 Testing the addressing scheme (break it on purpose)

Do each test, note the result, then **restore the correct setting** before the next one.

**Test 1: wrong mask (too big).** On PC-B1 (192.168.1.66) change mask to **255.255.255.0**.
- `ping 192.168.1.2` (PC-A1) → **Request timed out**. PC-B1 now thinks .2 is in its own network (both are in 192.168.1.0/24 by its mask), so it ARPs for .2 directly inside VLAN 20. PC-A1 is in VLAN 10 and never hears the ARP.
- `ping 192.168.1.65` (its gateway) → still works (same VLAN).
- Lesson: every host in a subnet must use the subnet's mask.

**Test 2: wrong mask (too small).** On PC-A2 change IP to 192.168.1.40 and mask to **255.255.255.224** (/27, which covers only .32 to .63). Keep gateway 192.168.1.1.
- `ping 192.168.1.2` (PC-A1, same real subnet) → fails or goes nowhere: PC-A2 thinks .2 is remote and tries to send it to gateway .1, but .1 is **outside** its /27, so it can't even reach its gateway. (Exact message in PT may be "Request timed out".)
- Lesson: the gateway must be inside the host's own subnet as defined by its mask.

**Test 3: wrong gateway.** Restore PC-A2. On PC-A1 set gateway to **192.168.1.65** (Lab B's gateway).
- `ping 192.168.1.3` (same subnet) → **works** (no gateway needed locally).
- `ping 192.168.1.66` (other subnet) → **Request timed out**: PC-A1 ARPs for .65 inside VLAN 10, nobody answers.
- Lesson: the gateway must be the router address in your own subnet. Wrong gateway = local works, remote fails. Classic exam symptom.

**Test 4: a host using the network or broadcast address.** Try to set PC-D1's IP to **192.168.1.192** or **192.168.1.255** with mask /26.
- PT normally rejects it with an error popup (network/broadcast addresses are not valid host addresses). If it accepts it, pings from that PC fail.
- Lesson: only first host to last host are usable (62 per /26).

**Test 5: IP outside the subnet's range.** Give PC-C1 192.168.1.70 /26 (that's Lab B's range) but leave it plugged into a VLAN 30 port with gateway .129.
- Ping anything → fails: its gateway .129 is not in its own subnet (.64/26), and the switch keeps it in VLAN 30 anyway.
- Lesson: IP plan and physical/VLAN placement must agree.

**Test 6: ping the subnet broadcast.** From PC-A1: `ping 192.168.1.63`.
- In PT you will usually see replies from several devices in Lab A (PC-A2 and the router sub-interface .1), because the packet is delivered to everyone in that subnet. Real Windows PCs usually ignore broadcast pings, so on real hardware you might get no replies; that's normal.
- Also try `ping 192.168.1.127` (Lab B's broadcast) from PC-A1: the router does not forward directed broadcasts by default (`no ip directed-broadcast`), so you get timeouts or only the router's reply.
- Lesson: broadcasts stay inside their subnet. That's the whole point of subnetting.

Write each test's result in a table in your record/journal: Test, Change made, Command, Result, Reason.

---

## 8. Viva questions

1. **What is subnetting and why do it?** Subnetting means **splitting one big network into smaller networks by borrowing some bits from the host part**. The main reason: **broadcasts stay inside each small subnet**, so there is less unwanted traffic and each lab is separated from the others for security.
2. **How many bits did you borrow and why?** **2 bits, because 2 bits give 2² = 4 combinations** (00, 01, 10, 11), which is exactly the 4 subnets we needed.
3. **What's the new mask?** **/26, which is 255.255.255.192.** The original /24 plus the 2 borrowed bits gives 26 network bits; in the last octet, 1100 0000 = 128 + 64 = 192.
4. **Block size and hosts per subnet?** Each subnet has **64 addresses** (6 host bits left, 2⁶ = 64), and **62 usable hosts** after removing the network and broadcast addresses.
5. **Why subtract 2?** Because in every subnet **the first address (all host bits 0) is the network address** and **the last address (all host bits 1) is the broadcast address**. Neither can be given to a PC.
6. **What are the network and broadcast addresses of the subnet containing 192.168.1.100/26?** Subnets start every 64: 0, 64, 128, 192. **100 is in the subnet starting at 64**, so **network 192.168.1.64** and **broadcast 192.168.1.127** (next subnet 128 minus 1).
7. **What is CIDR notation?** CIDR notation is **writing the mask as a slash and the number of network bits**, for example /26 instead of 255.255.255.192. It's shorter and lets you use any mask size, not just the old class A/B/C ones.
8. **FLSM vs VLSM?** **FLSM: all subnets are the same size** (same mask). **VLSM: subnets of different sizes** cut from one block, giving each lab only as many addresses as it needs, so less is wasted. You always give out the biggest one first.
9. **How does a host decide whether a destination is local or remote?** It **ANDs its own IP and the destination IP with its own mask** (keeps only the network part) and compares. **If they match, it's local** and the PC sends directly using ARP. **If not, it sends to the default gateway.**
10. **What happened with the wrong mask?** With a too-big mask, **the PC thought a host in another lab was in its own network**, so it tried ARP to find it directly instead of going through the router. Nobody answered, so the **ping timed out**.
11. **What happened with the wrong gateway?** **Pings inside the same subnet still worked**, because no gateway is needed for that. **Pings to other subnets failed**, because the PC was sending them to an address that isn't a router in its own subnet.
12. **What is router-on-a-stick?** It's a way to **route between VLANs using only one router port**. The port is **split into virtual sub-interfaces, one per VLAN**, and it connects to the switch with one trunk cable that carries all the VLANs.
13. **What does `encapsulation dot1Q 10` mean?** It tells that sub-interface to **handle frames tagged with VLAN 10**. dot1Q (IEEE 802.1Q) is the standard way of **adding a small tag with the VLAN number** to each frame on a trunk.
14. **Access vs trunk port?** An **access port belongs to one VLAN and goes to a PC**; frames have no tag. A **trunk port carries many VLANs** between switches or to a router, and **each frame gets a VLAN tag** so the other side knows which VLAN it belongs to.
15. **Why TTL 128 within a lab and 127 across labs?** TTL starts at 128 on a Windows/PT PC and **every router reduces it by 1**. Inside a lab no router is crossed, so it stays 128; **across labs R1 routes it once**, so it becomes 127.
16. **Does a router forward broadcasts?** **No.** Broadcasts **stay inside their own subnet**. Even a broadcast aimed at another subnet (a "directed broadcast") is blocked by default on Cisco routers.
17. **How many broadcast domains in your topology?** **Four, one per VLAN/subnet.** Each lab is its own broadcast domain, because the router separates them.
18. **What is a wildcard mask for /26?** **0.0.0.63.** A wildcard is the mask flipped: 255 − 192 = 63. Here **0 means "must match" and 63 means "any value in these bits"**. It is used in OSPF and ACL commands.
19. **Why not just use three router ports?** **The 2911 has only three Gigabit ports, but we need four gateways.** Sub-interfaces let **one physical port act as many virtual ports**, one per VLAN.
20. **What's the /30 used for in VLSM?** It's used for **links between two routers**. A /30 has 4 addresses, of which **exactly 2 are usable**, one for each router, so nothing is wasted.
