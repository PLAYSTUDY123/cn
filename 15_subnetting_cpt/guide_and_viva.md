# Experiment 15: Subnetting and Testing IP Addressing Schemes in Packet Tracer

> **Two correct versions of this experiment:**
> - **Version A (this file):** the class version: 2 subnets (/25), 1 router + 2 switches, router config only. Shortest to build.
> - **Version B: [README-version-B-4-subnets-vlans.md](README-version-B-4-subnets-vlans.md):** 4 subnets (/26), 1 router + 1 switch with VLANs + trunk (router-on-a-stick). More commands, shows more skill.
>
> Both are correct. Pick the one you have practised.

**Contents**
1. Aim
2. How to perform the practical
3. Important points / likely questions
4. The idea in plain English
5. Theory you need
6. Solution (full configs with comments)
7. Verify (expected outputs + break-it tests)
8. Viva questions

---

## 1. Aim

Implement Subnetting and Test IP Addressing Schemes using a packet tracer tool.

---

## 2. How to perform the practical

**Tools:** Cisco Packet Tracer, plus paper for the subnet table.
**Devices needed:** 1 router (**2911**), 2 switches (**2960**), 4 PCs.

Menu and device names may differ slightly by PT version. Hover over an icon in the bottom-left box to see its name.

### Topology at a glance

![Topology](images/01-topology.png)

This screenshot was taken **before** the router was configured. The red triangles on the router links turn **green after `no shutdown`**. The orange dots on the switch ports turn **green by themselves after about 30 seconds** (the switch is checking the port).

| From | Port | To | Port |
|---|---|---|---|
| Router0 | GigabitEthernet0/0 | Switch0 | GigabitEthernet0/1 |
| Router0 | GigabitEthernet0/1 | Switch1 | GigabitEthernet0/1 |
| Switch0 | FastEthernet0/1 | PC0 | FastEthernet0 |
| Switch0 | FastEthernet0/2 | PC1 | FastEthernet0 |
| Switch1 | FastEthernet0/1 | PC2 | FastEthernet0 |
| Switch1 | FastEthernet0/2 | PC3 | FastEthernet0 |

Left side (Switch0, PC0, PC1) = **Subnet 1**. Right side (Switch1, PC2, PC3) = **Subnet 2**. The router sits in the middle and joins the two.

### Step 0: Write the subnet table on paper first (2 minutes)

Given network: **192.168.1.0/24**. We need **2 subnets**.

Working (write this in the journal):
- Borrow **1 bit** from the host part → number of subnets = 2^1 = **2**.
- Host bits left = 8 − 1 = 7 → usable hosts per subnet = 2^7 − 2 = 128 − 2 = **126**.
- New prefix = 24 + 1 = **/25**.
- Last octet of mask = 1000 0000 = 128 → mask = **255.255.255.128**.
- Block size = 256 − 128 = **128**. So subnets start at **.0** and **.128**.

| Parameter | Subnet 1 | Subnet 2 |
|---|---|---|
| Network ID | 192.168.1.0 | 192.168.1.128 |
| First usable IP | 192.168.1.1 | 192.168.1.129 |
| Last usable IP | 192.168.1.126 | 192.168.1.254 |
| Broadcast IP | 192.168.1.127 | 192.168.1.255 |
| Subnet mask | 255.255.255.128 | 255.255.255.128 |

If the examiner gives a different network or a different number of subnets, use the recipe in section 5.1 and change the numbers. For 4 subnets, see "Only if the examiner asks" below.

### Step 1: Place the devices

Bottom-left device box: top row = category, bottom row = sub-type, models appear in the box to the right.

| Device | Picker path | Model to drag | Name (PT default) |
|---|---|---|---|
| Router | Network Devices → Routers | **2911** | Router0 |
| 2 switches | Network Devices → Switches | **2960** (2960-24TT) | Switch0, Switch1 |
| 4 PCs | End Devices → End Devices | **PC** (PC-PT) | PC0, PC1, PC2, PC3 |

Keep the default names. They match the class solution.

### Step 2: Cables

**Connections** (lightning icon) → **Copper Straight-Through** for every cable (PC to switch, and switch to router). Click the first device, pick the port from the list, then click the second device and pick its port. Use exactly the ports in the "Topology at a glance" table.

Tip: do the two router cables first: Router0 **Gig0/0** → Switch0 **Gig0/1**, then Router0 **Gig0/1** → Switch1 **Gig0/1**.

The router links stay **red** until you configure the router. That is normal.

### Step 3: IP addresses on the PCs

Click the PC → **Desktop** → **IP Configuration** → **Static**. Type IP, then **type the mask yourself**: PT auto-fills 255.255.255.0, which is **wrong** here. Then type the gateway.

| PC | IP address | Subnet mask | Default gateway |
|---|---|---|---|
| PC0 | 192.168.1.2 | 255.255.255.128 | 192.168.1.1 |
| PC1 | 192.168.1.3 | 255.255.255.128 | 192.168.1.1 |
| PC2 | 192.168.1.130 | 255.255.255.128 | 192.168.1.129 |
| PC3 | 192.168.1.131 | 255.255.255.128 | 192.168.1.129 |

The gateway is the router port on that PC's side. It is the **first usable IP** of that subnet.

📸 Take one screenshot of a PC's IP Configuration window (shows IP, /25 mask, gateway).

### How to enter commands on the router

1. Click Router0 → **CLI** tab.
2. If you see `Would you like to enter the initial configuration dialog? [yes/no]:`, type **`no`** and press Enter. Press Enter again to get the `Router>` prompt.
3. Copy the block, click in the CLI window and paste: **Ctrl+V on the Windows lab PC** (or right-click → Paste); Cmd+V on Mac. Press **Enter** once at the end so the last line runs.
4. If paste doesn't work, type it. Short forms: `en`, `conf t`, `int g0/0`, `ip add ...`, `no shut`, `wr`.
5. If the CLI gets stuck on "Translating...", press **Ctrl+Shift+6**.
6. Screenshots: **Win+Shift+S** on Windows (Mac: Cmd+Shift+4). Save the .pkt often with **Ctrl+S**.

The switches need **no configuration**. They work out of the box.

### Step 4: Configure Router0

Router0 → CLI → `no` at the dialog → paste:

```
enable
configure terminal
interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.128
no shutdown
exit
interface gigabitEthernet 0/1
ip address 192.168.1.129 255.255.255.128
no shutdown
exit
end
write memory
```

After `no shutdown`, the red triangles on the router links turn **green**. `write memory` saves the config (output: `Building configuration... [OK]`).

### Step 5: Verify on the router

At the `Router#` prompt:

```
show ip interface brief
show ip route
```

1. `show ip interface brief`: Gi0/0 = 192.168.1.1 **up/up**, Gi0/1 = 192.168.1.129 **up/up**. 📸
2. `show ip route`: two **C** lines, **192.168.1.0/25** on Gi0/0 and **192.168.1.128/25** on Gi0/1, plus two **L** lines (the router's own IPs, /32). 📸

Full expected outputs are in section 7.

### Step 6: Test connectivity (pings)

The class sheet says "PC1 → ping 192.168.1.3". But **192.168.1.3 is PC1 itself**, so that only pings itself. **Use PC0 as the source instead** (it tests PC0 → PC1 properly). If the examiner wants PC1 as the source, ping 192.168.1.2 (PC0) instead of .3.

**PC0** → **Desktop** → **Command Prompt**:

```
ping 192.168.1.3
ping 192.168.1.130
ping 192.168.1.131
```

| Command | Goes to | Expected |
|---|---|---|
| `ping 192.168.1.3` | PC1, same subnet | 4 replies, **TTL=128** (no router crossed) |
| `ping 192.168.1.130` | PC2, other subnet | replies, **TTL=127** (router crossed once). The **first one may say "Request timed out"**: that is ARP, just ping again |
| `ping 192.168.1.131` | PC3, other subnet | replies, **TTL=127** |

📸 Screenshot the Command Prompt showing TTL=128 and TTL=127 together.

Optional extras if time permits: `ping 192.168.1.1` (own gateway, TTL=255) and `tracert 192.168.1.131` (2 hops: 192.168.1.1, then 192.168.1.131).

Save the .pkt file (Ctrl+S).

### Sample inputs (what to test)

From **PC0** → Desktop → Command Prompt:

| Type | What it tests | Expected result |
|---|---|---|
| `ping 192.168.1.3` | PC1, same subnet | replies, **TTL=128** |
| `ping 192.168.1.1` | own gateway (Gi0/0) | replies, TTL=255 |
| `ping 192.168.1.129` | router's other port | replies, TTL=255 |
| `ping 192.168.1.130` | PC2, Subnet 2 | replies, **TTL=127** (first may time out: ARP) |
| `ping 192.168.1.131` | PC3, Subnet 2 | replies, TTL=127 |
| `tracert 192.168.1.131` | path to PC3 | 2 hops: 192.168.1.1, then 192.168.1.131 |

On Router0 (`Router#` prompt):

| Type | Expected result |
|---|---|
| `show ip interface brief` | Gi0/0 192.168.1.1 and Gi0/1 192.168.1.129, both **up / up** |
| `show ip route` | C 192.168.1.0/25, C 192.168.1.128/25, plus L .1/32 and L .129/32 |

### Step 7: Test the addressing scheme (break it on purpose)

This is the "test IP addressing schemes" part of the aim. Do one test, note the result, **put the correct value back**, then do the next.

| # | Change | Then type | Expected |
|---|---|---|---|
| 1 | **PC2 mask → 255.255.255.0** | on PC2: `ping 192.168.1.2` | **fails**. PC2 now thinks .2 is in its own network, so it doesn't send to the router |
| 2 | **PC0 gateway → 192.168.1.129** | on PC0: `ping 192.168.1.3`, then `ping 192.168.1.130` | same subnet **works**, other subnet **fails** |
| 3 | **PC1 IP → 192.168.1.127** (or PC3 IP → 192.168.1.128) | try to apply it | PT shows an **error**: that is a broadcast / network address, not a host address |
| 4 | **PC1 IP → 192.168.1.140**, gateway stays .1 | on PC1: `ping 192.168.1.1` | **fails**: .140 belongs to Subnet 2, but PC1 is plugged into the Subnet 1 side |
| 5 | none | on PC0: `ping 192.168.1.255` (Subnet 2 broadcast) | timeouts: the **router does not forward broadcasts** |

📸 Screenshot each failure. Make a small table in your journal: Test, Change made, Command, Result, Reason. Full explanation of each test is in section 7.2.

### Only if the examiner asks: 4 subnets (/26)

The class solution uses 2 subnets. If the examiner says "make 4 subnets":

- Borrow **2 bits** → 2^2 = **4 subnets**. Host bits left = 6 → 2^6 − 2 = **62 hosts** each.
- Prefix **/26**, mask **255.255.255.192** (1100 0000 = 192). Block size = 256 − 192 = **64**.

| Subnet | Network | Usable range | Broadcast |
|---|---|---|---|
| 1 | 192.168.1.0 | .1 – .62 | .63 |
| 2 | 192.168.1.64 | .65 – .126 | .127 |
| 3 | 192.168.1.128 | .129 – .190 | .191 |
| 4 | 192.168.1.192 | .193 – .254 | .255 |

What changes in the lab: every mask becomes **255.255.255.192**, and each subnet needs its own router port as gateway (first usable IP: .1, .65, .129, .193). The 2911 has only **3** Gigabit ports, so for 4 subnets you need either **another router**, or **router-on-a-stick** (one router port split into sub-interfaces, with VLANs on the switch). Just explain this; you don't need to build it unless asked.

Quick check with the /25 PCs: PC0 .2 and PC1 .3 would still be in subnet 1, PC2 .130 and PC3 .131 in subnet 3, so only the mask and router mask would change for a 2-switch version.

### What to say to the examiner

> "I was given 192.168.1.0/24 and needed two subnets. I borrowed 1 bit from the host part, so 2 to the power 1 gives 2 subnets, and 7 host bits are left, so 2 to the power 7 minus 2 gives 126 usable hosts in each. The new mask is /25, which is 255.255.255.128, and the block size is 128. So subnet 1 is 192.168.1.0 to .127 and subnet 2 is .128 to .255. Each subnet has its own switch, and the router's two ports are the gateways: .1 and .129. Ping inside a subnet gives TTL 128, and to the other subnet it gives TTL 127, because the router took one off. Then I tested the scheme: a wrong mask makes the PC think a remote host is local, a wrong gateway means local works but remote fails, and the network and broadcast addresses can't be given to a PC."

### If something goes wrong

| Problem | Fix |
|---|---|
| Router links still red | Forgot `no shutdown`. `conf t`, `int g0/0`, `no shutdown` (same for g0/1). |
| Switch-to-PC dots still orange | Wait 30 seconds. Or click the fast-forward (Fast Forward Time) button at the bottom. |
| Cable on wrong router port | Check with `show ip interface brief`: the IP must be on the port whose cable goes to that side. Delete the cable and redo it. |
| Same subnet works, other subnet fails | Wrong gateway on the PC, or wrong mask (still 255.255.255.0). Check with `ipconfig` on the PC. |
| Pings fail right after typing IPs | Mask auto-filled as 255.255.255.0. Change to **255.255.255.128**. |
| First ping times out | ARP is finding the MAC address. Ping again. |
| `% Invalid input detected` | Typo. Check spelling, or use short forms (`int g0/0`). |
| `% ... overlaps with GigabitEthernet0/0` | Both ports given addresses in the same subnet. Gi0/1 must be .129 with /25 mask. |
| CLI freezes on "Translating..." | Typo treated as a hostname. Press **Ctrl+Shift+6**. |
| Setup dialog on router | Fresh router. Type `no`. |
| A break-it test still "works" | You didn't change the value, or didn't restore the earlier test. Check `ipconfig`. |
| PT asks for NetAcad login on startup | Use "Guest login" if offered, or log in with your NetAcad account. Ask the lab assistant if neither works. |
| Need binary on the PC | Windows: Calculator → menu → **Programmer** mode. Paper is faster in the exam. |

---

## 3. Important points / likely questions for this practical

- **How many bits borrowed and why?** I borrowed **1 bit, because 1 bit gives 2^1 = 2 combinations** (0 and 1), which means 2 subnets.
- **New mask, block size, hosts?** The mask becomes **/25 = 255.255.255.128**. Each subnet has **128 addresses (the block size)**, and **126 can be given to devices**.
- **Why subtract 2?** In every subnet **the first address is the network's own name (network address) and the last is the broadcast address** (send to everyone). Neither can be given to a PC, so 128 − 2 = 126.
- **Which subnet is 192.168.1.200 in?** Subnets start every 128: 0 and 128. **200 is 128 or more, so it is in Subnet 2** (network .128, broadcast .255).
- **How does a PC decide local or remote?** It **applies its own mask to its own IP and to the destination IP** and compares the network parts. **Same = local**, so it sends directly (finding the MAC with ARP). **Different = remote**, so it sends to the gateway.
- **Wrong mask vs wrong gateway?** With a **wrong mask the PC makes the wrong local/remote decision**. With a **wrong gateway, PCs in the same subnet still work, but the other subnet fails**.
- **Why TTL 128 vs 127?** TTL starts at 128 on the PC and **every router takes 1 off**. Same subnet: no router, stays 128. Other subnet: through Router0 once, becomes 127.
- **How many broadcast domains?** **Two, one per subnet.** The router does not pass broadcasts from one side to the other.
- **Why does each router port need a different subnet?** A router **joins different networks**. Two ports in the same subnet would overlap, and IOS refuses it.
- **Why no switch config?** The 2960 works **out of the box**: all ports are in VLAN 1, so it just forwards frames by MAC address.

---

## 4. The idea in plain English

You are given one network, **192.168.1.0/24**, which is 256 addresses. But you have two groups of PCs (say two labs), and you want each group in its own network. If everyone shared one network, every broadcast (like ARP) from any PC would reach every PC. So you **subnet**: you cut the /24 into two equal halves of 128 addresses each. Each half is a /25.

- Left half: **192.168.1.0 to 192.168.1.127** (Subnet 1, Switch0, PC0 and PC1).
- Right half: **192.168.1.128 to 192.168.1.255** (Subnet 2, Switch1, PC2 and PC3).

Two different networks can't talk directly. They need a **router** in between. Router0 has one port in each subnet. That port's IP is the **gateway** for the PCs on that side. When PC0 wants PC2, PC0 sees "PC2 is not in my subnet", sends the packet to its gateway .1, and the router forwards it out of the other port to PC2.

After it works, we **test the addressing scheme** by breaking it on purpose: wrong mask, wrong gateway, using the network or broadcast address as a PC's IP. Each failure shows why the numbers in the subnet table matter.

```
                          Router0 (2911)
               Gi0/0 192.168.1.1   Gi0/1 192.168.1.129
                   /25    |               |    /25
                          |               |
                     Gi0/1|               |Gi0/1
                  +---------+           +---------+
                  | Switch0 |           | Switch1 |
                  +---------+           +---------+
                 Fa0/1   Fa0/2         Fa0/1   Fa0/2
                   |       |             |       |
                  PC0     PC1           PC2     PC3
                  .2      .3            .130    .131
                gw .1   gw .1         gw .129  gw .129

          Subnet 1: 192.168.1.0/25     Subnet 2: 192.168.1.128/25
          hosts .1 - .126              hosts .129 - .254
          broadcast .127               broadcast .255
```

---

## 5. Theory you need

### 5.1 The subnetting recipe (same method as notes/05-all-the-maths.md §4.3)

1. **Subnets needed → borrow s bits** so that 2^s ≥ subnets.
2. **Host bits left h** = 32 − new prefix. **Usable hosts = 2^h − 2.**
3. **New prefix** = old prefix + s. Write the mask.
4. **Block size ("magic number") = 256 − the interesting mask octet** (the octet that is not 255 or 0). Same as 2^h when the change is in the last octet.
5. Subnets start at 0, block, 2 × block, ...
6. For each subnet: **network** = its start. **First host** = start + 1. **Broadcast** = next start − 1. **Last host** = broadcast − 1.

Why −2: host bits all 0 = network address, host bits all 1 = broadcast address. Neither can go on a PC.

### 5.2 Our problem: 192.168.1.0/24 into 2 subnets

- 2 subnets → 2^1 = 2 → **borrow 1 bit**.
- New prefix = 24 + 1 = **/25**. Host bits = 32 − 25 = 7.
- Mask last octet = 1000 0000 = **128** → **255.255.255.128**.
- Magic number = 256 − 128 = **128**. Usable hosts = 2^7 − 2 = **126**.
- Subnets start at **0** and **128**.

| Subnet | Network | First host (gateway) | Last host | Broadcast | Usable |
|---|---|---|---|---|---|
| 1 | 192.168.1.0 | 192.168.1.1 | 192.168.1.126 | 192.168.1.127 | 126 |
| 2 | 192.168.1.128 | 192.168.1.129 | 192.168.1.254 | 192.168.1.255 | 126 |

### 5.3 How to find network / broadcast / range for any IP

Example: **192.168.1.200/25**.
1. Mask octet = 128, magic number = 256 − 128 = 128.
2. Round 200 **down** to a multiple of 128 → **128**. So network = 192.168.1.128.
3. Next network = 128 + 128 = 256 (past the end), so broadcast = 256 − 1 = **255**.
4. Usable range = **.129 to .254**.

**Binary (AND) method**, same answer: 200 = 1100 1000. AND with 1000 0000 → 1000 0000 = 128. Network = 192.168.1.128.

### 5.4 CIDR notation

CIDR writes the mask as **/number of network bits**. /24 = 255.255.255.0, /25 = 255.255.255.128, /26 = 255.255.255.192, /27 = .224, /28 = .240, /29 = .248, /30 = .252. It also means masks are no longer stuck to the old class A/B/C sizes.

Wildcard for /25 (used in OSPF/ACL commands): 255 − 128 = 127 → **0.0.0.127**.

### 5.5 What a PC does with its mask (needed for the break-it tests)

Before sending, a PC ANDs its own IP and the destination IP with **its own mask**. Same result → "local, find the MAC with ARP and send directly". Different → "remote, send to my gateway". A wrong mask makes the PC take the wrong decision.

### 5.6 Short VLSM example (unequal sizes)

Same 192.168.1.0/24, but needs are: Lab A 100 hosts, Lab B 50, Lab C 20, plus one router-to-router link (2 hosts). **Recipe: biggest first, give each the smallest block that fits hosts + 2, place back-to-back.**

| Need | Hosts + 2 | Block | Prefix / mask | Network | Usable range | Broadcast |
|---|---|---|---|---|---|---|
| Lab A, 100 | 102 | 128 | /25 · 255.255.255.128 | 192.168.1.0 | .1 – .126 | .127 |
| Lab B, 50 | 52 | 64 | /26 · 255.255.255.192 | 192.168.1.128 | .129 – .190 | .191 |
| Lab C, 20 | 22 | 32 | /27 · 255.255.255.224 | 192.168.1.192 | .193 – .222 | .223 |
| Link, 2 | 4 | 4 | /30 · 255.255.255.252 | 192.168.1.224 | .225 – .226 | .227 |

---

## 6. Solution

### 6.1 IP plan

| Device | Interface | IP | Mask | Gateway | Connected to |
|---|---|---|---|---|---|
| Router0 | Gi0/0 | 192.168.1.1 | 255.255.255.128 | | Switch0 Gi0/1 |
| Router0 | Gi0/1 | 192.168.1.129 | 255.255.255.128 | | Switch1 Gi0/1 |
| PC0 | Fa0 | 192.168.1.2 | 255.255.255.128 | 192.168.1.1 | Switch0 Fa0/1 |
| PC1 | Fa0 | 192.168.1.3 | 255.255.255.128 | 192.168.1.1 | Switch0 Fa0/2 |
| PC2 | Fa0 | 192.168.1.130 | 255.255.255.128 | 192.168.1.129 | Switch1 Fa0/1 |
| PC3 | Fa0 | 192.168.1.131 | 255.255.255.128 | 192.168.1.129 | Switch1 Fa0/2 |

Switch0 and Switch1: no configuration.

### 6.2 Router0 (with comments)

```
enable                                         ! go to privileged mode (Router#)
configure terminal                             ! go to global config mode
interface gigabitEthernet 0/0                  ! port facing Switch0 (Subnet 1)
ip address 192.168.1.1 255.255.255.128         ! first usable IP of Subnet 1 = gateway
no shutdown                                    ! router ports are off by default
exit
interface gigabitEthernet 0/1                  ! port facing Switch1 (Subnet 2)
ip address 192.168.1.129 255.255.255.128       ! first usable IP of Subnet 2 = gateway
no shutdown
exit
end                                            ! back to Router#
write memory                                   ! save running-config to startup-config
```

The router does not need any routing protocol here: both subnets are **directly connected**, so the router already knows them.

---

## 7. Verify

### 7.1 Expected outputs

**Router# show ip interface brief**
```
Interface              IP-Address      OK? Method Status                Protocol
GigabitEthernet0/0     192.168.1.1     YES manual up                    up
GigabitEthernet0/1     192.168.1.129   YES manual up                    up
GigabitEthernet0/2     unassigned      YES unset  administratively down down
Vlan1                  unassigned      YES unset  administratively down down
```
Gi0/2 is down because we didn't use it. That's fine.

**Router# show ip route**
```
Codes: L - local, C - connected, S - static, R - RIP, M - mobile, B - BGP
       ...

Gateway of last resort is not set

     192.168.1.0/24 is variably subnetted, 4 subnets, 2 masks
C       192.168.1.0/25 is directly connected, GigabitEthernet0/0
L       192.168.1.1/32 is directly connected, GigabitEthernet0/0
C       192.168.1.128/25 is directly connected, GigabitEthernet0/1
L       192.168.1.129/32 is directly connected, GigabitEthernet0/1
```
**C** = a connected network (our two subnets). **L** = the router's own IP on that port (/32 means exactly one address). The two C lines are the subnet table, live in the router.

**PC0 pings**
```
C:\>ping 192.168.1.3

Pinging 192.168.1.3 with 32 bytes of data:

Reply from 192.168.1.3: bytes=32 time<1ms TTL=128
Reply from 192.168.1.3: bytes=32 time<1ms TTL=128
Reply from 192.168.1.3: bytes=32 time<1ms TTL=128
Reply from 192.168.1.3: bytes=32 time<1ms TTL=128

C:\>ping 192.168.1.130

Pinging 192.168.1.130 with 32 bytes of data:

Request timed out.
Reply from 192.168.1.130: bytes=32 time<1ms TTL=127
Reply from 192.168.1.130: bytes=32 time<1ms TTL=127
Reply from 192.168.1.130: bytes=32 time<1ms TTL=127
```
The first "Request timed out" is ARP (the PC and router are finding MAC addresses). Ping again and all 4 replies come.

**PC0 tracert 192.168.1.131**
```
Tracing route to 192.168.1.131 over a maximum of 30 hops:

  1   0 ms      0 ms      0 ms      192.168.1.1
  2   0 ms      0 ms      0 ms      192.168.1.131

Trace complete.
```

### 7.2 Testing the addressing scheme (break it on purpose)

Do each test, note the result, then **restore the correct setting** before the next one.

**Test 1: wrong mask.** On PC2 (192.168.1.130) change mask to **255.255.255.0**.
- `ping 192.168.1.2` (PC0) → **Request timed out**. With a /24 mask, PC2 thinks .2 is in its own network, so it tries to find .2 with ARP on its own switch instead of sending to the router. PC0 is on the other side and never hears it.
- `ping 192.168.1.129` (its gateway) → still works.
- Lesson: every host in a subnet must use the subnet's mask.

**Test 2: wrong gateway.** Restore PC2. On PC0 set gateway to **192.168.1.129** (the other side's gateway).
- `ping 192.168.1.3` (PC1, same subnet) → **works** (no gateway needed locally).
- `ping 192.168.1.130` (PC2) → **fails**. PC0 tries to reach .129 on its own side, and nobody there has that address.
- Lesson: the gateway must be the router IP **in your own subnet**. Wrong gateway = local works, remote fails.

**Test 3: network or broadcast address as a host.** Try PC1 IP **192.168.1.127** or PC3 IP **192.168.1.128**, mask /25.
- PT shows an **error popup** (that address is the broadcast / network address of the subnet). If it ever accepts it, pings from that PC fail.
- Lesson: only .1–.126 and .129–.254 are usable.

**Test 4: IP from the wrong subnet.** Give PC1 **192.168.1.140** /25, gateway still .1, still on Switch0.
- `ping 192.168.1.1` → **fails**. .140 belongs to Subnet 2, so its gateway .1 is not in its own subnet, and it is plugged into the Subnet 1 side anyway.
- Lesson: the IP plan must match where the PC is physically connected.

**Test 5: broadcasts stay inside.** From PC0: `ping 192.168.1.127` (own subnet broadcast).
- In PT you usually see replies from devices on the Subnet 1 side (PC1, router .1). Then `ping 192.168.1.255` (Subnet 2 broadcast) → **timeouts**: the router does not forward broadcasts to the other subnet.
- Lesson: broadcasts stay inside their subnet. That is a main reason to subnet.

Write each result in your journal table: Test, Change made, Command, Result, Reason.

---

## 8. Viva questions

1. **What is subnetting?** It means **splitting one big network into smaller networks by borrowing bits from the host part**. Here I split 192.168.1.0/24 into two /25 networks.
2. **Why do subnetting?** **Broadcasts stay inside each small subnet**, so there is less unwanted traffic. It also keeps groups separate and uses addresses better.
3. **How many bits did you borrow?** **1 bit, because 2^1 = 2**, and I needed 2 subnets.
4. **What is the new mask?** **/25, which is 255.255.255.128.** In the last octet, 1000 0000 = 128.
5. **How many hosts per subnet?** **126.** There are 7 host bits, 2^7 = 128 addresses, minus 2 for network and broadcast.
6. **Why subtract 2?** **The first address is the network address and the last is the broadcast address.** Neither can be given to a PC.
7. **What are the network and broadcast of Subnet 2?** **Network 192.168.1.128, broadcast 192.168.1.255.** Usable hosts are .129 to .254.
8. **What is the block size or magic number?** It is **256 minus the mask octet**: 256 − 128 = 128. It tells you **how far apart the subnets start**: .0 and .128.
9. **Which subnet is 192.168.1.100 in?** **Subnet 1**, because 100 is less than 128. Network .0, broadcast .127.
10. **What is CIDR?** It is **writing the mask as a slash and the number of network bits**, like /25 instead of 255.255.255.128.
11. **Why does each router port have a different subnet?** A **router connects different networks**. Each port is the gateway of one subnet, and two ports can't be in the same subnet.
12. **What is the default gateway?** It is **the router's IP in the PC's own subnet**. The PC sends anything for another network to it.
13. **How does a PC know if the destination is local?** It **ANDs both IPs with its own mask and compares**. Same result means local, different means send to the gateway.
14. **Why TTL 128 in the same subnet and 127 across?** **Every router reduces TTL by 1.** Same subnet crosses no router, other subnet crosses Router0 once.
15. **Why did the first cross-subnet ping time out?** **ARP.** The PC and router were still finding each other's MAC addresses; later pings work.
16. **What happened with the wrong mask?** **The PC thought a remote host was local**, so it didn't use the router, and the ping timed out.
17. **What happened with the wrong gateway?** **Same-subnet pings still worked, but pings to the other subnet failed**, because the PC sent them to an address that isn't its router.
18. **Does a router forward broadcasts?** **No.** Broadcasts stay in their own subnet.
19. **How many broadcast domains in your topology?** **Two**, one per subnet, because the router separates them.
20. **What does `show ip route` show here?** **Two C (connected) routes**, 192.168.1.0/25 and 192.168.1.128/25, and **two L (local) routes** for the router's own IPs.
21. **Why didn't you configure a routing protocol?** Both subnets are **directly connected** to the same router, so it already knows them.
22. **What does `no shutdown` do?** It **turns the router port on**. Router ports are off by default, which is why the links were red.
23. **What does `write memory` do?** It **saves the running config to startup config**, so it survives a reboot.
24. **Why straight-through cables?** PC to switch and switch to router are **different types of devices**, so a straight-through cable is used.
25. **If you needed 4 subnets?** **Borrow 2 bits: /26, mask 255.255.255.192, 62 hosts each**, starting at .0, .64, .128, .192. I would need more router ports or router-on-a-stick.
26. **What is FLSM vs VLSM?** **FLSM: all subnets are the same size** (like our two /25s). **VLSM: subnets of different sizes** so less is wasted.
27. **What is the wildcard mask for /25?** **0.0.0.127.** It is the mask flipped (255 − 128), used in OSPF and ACL commands.
