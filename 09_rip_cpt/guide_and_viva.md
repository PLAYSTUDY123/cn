# Experiment 9: Dynamic Routing Deployment via RIP

**Contents**
1. Aim
2. How to perform the practical
3. Important points / likely questions
4. The idea in plain English
5. Theory you need
6. Solution (all configs in one place, with comments)
7. Verify (expected outputs)
8. RIP vs OSPF
9. Viva questions

---

## 1. Aim

Dynamic Routing Deployment via RIP.

---

## 2. How to perform the practical

**Tools:** Cisco Packet Tracer only (same on Windows and Mac; the lab PCs are Windows).
**Devices needed:** 3 routers (**2911**) and 3 PCs. **No switches**: each PC plugs straight into its router.

This is **the same network and the same IPs as Experiment 8 (OSPF)**. Steps 1 to 6 are identical. Only the routing part (Step 7 onwards) changes.

### Topology at a glance

![Topology](images/01-topology.png)

Three routers in a **straight line** (R1 — R2 — R3), each with one PC below it. In this picture the links are **red** because it was taken before `no shutdown`. They turn **green** once both ends of a link have an IP and `no shutdown`.

**Connections**

| From | Interface | To | Interface |
|---|---|---|---|
| R1 | GigabitEthernet0/0 | R2 | GigabitEthernet0/0 |
| R2 | GigabitEthernet0/1 | R3 | GigabitEthernet0/0 |
| R1 | GigabitEthernet0/1 | PC1 | FastEthernet0 |
| R2 | GigabitEthernet0/2 | PC2 | FastEthernet0 |
| R3 | GigabitEthernet0/1 | PC3 | FastEthernet0 |

**IP addresses**

| Device | Interface | IP address | Subnet mask | Default gateway |
|---|---|---|---|---|
| R1 | G0/0 | 10.0.12.1 | 255.255.255.252 | – |
| R1 | G0/1 | 192.168.1.1 | 255.255.255.0 | – |
| R2 | G0/0 | 10.0.12.2 | 255.255.255.252 | – |
| R2 | G0/1 | 10.0.23.1 | 255.255.255.252 | – |
| R2 | G0/2 | 192.168.2.1 | 255.255.255.0 | – |
| R3 | G0/0 | 10.0.23.2 | 255.255.255.252 | – |
| R3 | G0/1 | 192.168.3.1 | 255.255.255.0 | – |
| PC1 | Fa0 | 192.168.1.10 | 255.255.255.0 | 192.168.1.1 |
| PC2 | Fa0 | 192.168.2.10 | 255.255.255.0 | 192.168.2.1 |
| PC3 | Fa0 | 192.168.3.10 | 255.255.255.0 | 192.168.3.1 |

Five networks in total: two router-to-router links (10.0.12.0/30 and 10.0.23.0/30) and three LANs (192.168.1.0, 192.168.2.0, 192.168.3.0, all /24). Each PC's gateway is its router's LAN IP.

Menu and device names may differ slightly by PT version. Hover over an icon in the bottom-left box to see its name.

### Step 1: Add devices

Bottom-left device box: top row = category, bottom row = sub-type, models appear in the box to the right.

| Device | Picker path | Model to drag | Rename to |
|---|---|---|---|
| 3 routers | Network Devices → Routers | **2911** | R1, R2, R3 |
| 3 PCs | End Devices → End Devices | **PC** (PC-PT) | PC1, PC2, PC3 |

Put R1, R2, R3 in a row and one PC under each router, like the picture. To rename: click the device → **Config** tab → Display Name.

### Step 2: Connect all devices

Click **Connections** (the lightning icon). Use **Copper Cross-Over** (dashed line) for all five cables. Router-to-router and router-to-PC are "like devices", so cross-over is the textbook answer. (2911 Gigabit ports sort out the cable type by themselves, so straight-through usually comes up too.)

After picking the cable, click the first device, choose the exact port from the list, then click the second device and choose its port. Follow the **Connections** table above, in that order.

The **Automatic** cable (lightning bolt, "Automatically Choose Connection Type") also works and picks the first free port. If you connect in exactly the table order (R1–R2, then R2–R3, then R1–PC1, R2–PC2, R3–PC3), it happens to pick the same ports. Hover over each cable end afterwards to check.

All links stay **red** for now. That's normal: router ports are shut down until we configure them.

### Step 3: Set the PC IP addresses

Click the PC → **Desktop** → **IP Configuration** → **Static**. Fill in:

| PC | IP address | Subnet mask | Default gateway |
|---|---|---|---|
| PC1 | 192.168.1.10 | 255.255.255.0 | 192.168.1.1 |
| PC2 | 192.168.2.10 | 255.255.255.0 | 192.168.2.1 |
| PC3 | 192.168.3.10 | 255.255.255.0 | 192.168.3.1 |

Don't forget the **default gateway**. Without it the PC can't send anything outside its own LAN.

### How to enter commands on a router (same for R1, R2, R3)

1. Click the router → **CLI** tab.
2. At `Would you like to enter the initial configuration dialog? [yes/no]:` type `no` and press Enter. Press Enter again to get `Router>`.
3. Copy the block for that router, click in the CLI window and paste with **Ctrl+V** (or right-click → Paste). On a Mac it's Cmd+V. Press **Enter** once at the end so the last line runs.
4. If paste doesn't work, type it. Short forms work: `en`, `conf t`, `int g0/0`, `ip add`, `no sh`, `ver 2`, `no au`.
5. If the CLI gets stuck on "Translating...", press **Ctrl+Shift+6**.
6. Screenshots: **Win+Shift+S** (Mac: Cmd+Shift+4). Save the .pkt often with **Ctrl+S**.

### Step 4: Configure router interfaces

These are exactly the class commands: hostname, IP address, `no shutdown`.

**R1**
```
enable
configure terminal
hostname R1
interface gigabitEthernet 0/0
ip address 10.0.12.1 255.255.255.252
no shutdown
exit
interface gigabitEthernet 0/1
ip address 192.168.1.1 255.255.255.0
no shutdown
exit
end
```

**R2**
```
enable
configure terminal
hostname R2
interface gigabitEthernet 0/0
ip address 10.0.12.2 255.255.255.252
no shutdown
exit
interface gigabitEthernet 0/1
ip address 10.0.23.1 255.255.255.252
no shutdown
exit
interface gigabitEthernet 0/2
ip address 192.168.2.1 255.255.255.0
no shutdown
exit
end
```

**R3**
```
enable
configure terminal
hostname R3
interface gigabitEthernet 0/0
ip address 10.0.23.2 255.255.255.252
no shutdown
exit
interface gigabitEthernet 0/1
ip address 192.168.3.1 255.255.255.0
no shutdown
exit
end
```

After `no shutdown` on both ends, the little link markers turn **green** (give it a few seconds, or press **Fast Forward Time** at the bottom right).

### Step 5: Verify interface configuration

On each router (at the `#` prompt):
```
show ip interface brief
```
R1 should look like this (📸):
```
Interface              IP-Address      OK? Method Status                Protocol
GigabitEthernet0/0     10.0.12.1       YES manual up                    up
GigabitEthernet0/1     192.168.1.1     YES manual up                    up
GigabitEthernet0/2     unassigned      YES unset  administratively down down
Vlan1                  unassigned      YES unset  administratively down down
```
The ports you configured must say **up / up**. R1's G0/2 is unused, so "administratively down" there is fine. If a port shows **down / down**, the other end isn't configured yet or the cable is wrong.

### Step 6: Test connectivity BEFORE RIP

PC1 → **Desktop** → **Command Prompt**:
```
ping 192.168.1.1
ping 192.168.3.10
```

| Ping | Result | Why |
|---|---|---|
| `ping 192.168.1.1` (R1, PC1's gateway) | **Success** | Same LAN, directly connected |
| `ping 192.168.3.10` (PC3) | **Fail** | R1 has no route to 192.168.3.0 yet |

The fail should look like `Request timed out.` or `Reply from 192.168.1.1: Destination host unreachable.` Both mean no route. 📸 This is the "before" proof that we need a routing protocol.

### Step 7: Configure RIPv2

Each router gets the same 4 RIP lines, plus its own LAN:

| Line | What it does |
|---|---|
| `router rip` | Start RIP |
| `version 2` | Use RIPv2 (sends the subnet mask with each route) |
| `no auto-summary` | Send the real subnets (10.0.12.0/30), not one big 10.0.0.0/8 |
| `network 10.0.0.0` | Turn RIP on for **both** 10.x links in one line |
| `network 192.168.X.0` | Turn RIP on for this router's LAN |

RIP's `network` command takes **no mask**. It only wants the main (classful) network.

**R1**
```
enable
configure terminal
router rip
version 2
no auto-summary
network 10.0.0.0
network 192.168.1.0
exit
end
```

**R2**
```
enable
configure terminal
router rip
version 2
no auto-summary
network 10.0.0.0
network 192.168.2.0
exit
end
```

**R3**
```
enable
configure terminal
router rip
version 2
no auto-summary
network 10.0.0.0
network 192.168.3.0
exit
end
```

RIP sends updates every **30 seconds**, and the far LAN needs two rounds to reach R1. So wait **30–60 s**, or press **Fast Forward Time** a few times.

### Step 8: Verify the RIP configuration

On all three routers:
```
show ip protocols
```
R1 should look like this (📸):
```
Routing Protocol is "rip"
Sending updates every 30 seconds, next due in 12 seconds
Invalid after 180 seconds, hold down 180, flushed after 240
Outgoing update filter list for all interfaces is not set
Incoming update filter list for all interfaces is not set
Redistributing: rip
Default version control: send version 2, receive 2
  Interface             Send  Recv  Triggered RIP  Key-chain
  GigabitEthernet0/0    2     2
  GigabitEthernet0/1    2     2
Automatic network summarization is not in effect
Maximum path: 4
Routing for Networks:
        10.0.0.0
        192.168.1.0
Passive Interface(s):
Routing Information Sources:
        Gateway         Distance      Last Update
        10.0.12.2            120      00:00:08
Distance: (default is 120)
```
This one screen proves 4 things. Point at each:
- **send version 2, receive 2** → `version 2` worked.
- **Automatic network summarization is not in effect** → `no auto-summary` worked.
- **Routing for Networks: 10.0.0.0, 192.168.1.0** → the two `network` lines.
- **Routing Information Sources: 10.0.12.2** → R1 is hearing updates from R2. (On R2 you'll see two sources: 10.0.12.1 and 10.0.23.2.)

### Step 9: Verify the routing table

On each router:
```
show ip route
```
R1 should look like this (📸):
```
Gateway of last resort is not set

     10.0.0.0/8 is variably subnetted, 3 subnets, 2 masks
C       10.0.12.0/30 is directly connected, GigabitEthernet0/0
L       10.0.12.1/32 is directly connected, GigabitEthernet0/0
R       10.0.23.0/30 [120/1] via 10.0.12.2, 00:00:21, GigabitEthernet0/0
     192.168.1.0/24 is variably subnetted, 2 subnets, 2 masks
C       192.168.1.0/24 is directly connected, GigabitEthernet0/1
L       192.168.1.1/32 is directly connected, GigabitEthernet0/1
R    192.168.2.0/24 [120/1] via 10.0.12.2, 00:00:21, GigabitEthernet0/0
R    192.168.3.0/24 [120/2] via 10.0.12.2, 00:00:21, GigabitEthernet0/0
```
- **C** = directly connected, **L** = the router's own IP, **R** = learned by RIP.
- `[120/2]` to PC3's LAN: 120 is RIP's administrative distance, **2 is the hop count** (R2, then R3).
- `00:00:21` is "last update 21 s ago". It resets about every 30 s.
- `show ip route rip` shows only the R lines.

The R routes on each router:

| Router | R routes |
|---|---|
| R1 | 10.0.23.0/30 [120/1], 192.168.2.0/24 [120/1], 192.168.3.0/24 [120/2], all via 10.0.12.2 |
| R2 | 192.168.1.0/24 [120/1] via 10.0.12.1, 192.168.3.0/24 [120/1] via 10.0.23.2 |
| R3 | 10.0.12.0/30 [120/1], 192.168.2.0/24 [120/1], 192.168.1.0/24 [120/2], all via 10.0.23.1 |

### Step 10: Test end-to-end connections

From each PC's Command Prompt:

| On | Command | Expected |
|---|---|---|
| PC1 | `ping 192.168.2.10` | Replies, **TTL=126** |
| PC1 | `ping 192.168.3.10` | Replies, **TTL=125** 📸 |
| PC2 | `ping 192.168.1.10` | Replies, TTL=126 |
| PC2 | `ping 192.168.3.10` | Replies, TTL=126 |
| PC3 | `ping 192.168.1.10` | Replies, TTL=125 📸 |
| PC3 | `ping 192.168.2.10` | Replies, TTL=126 |

The **first ping may time out** once or twice. That's ARP (each router finding the next MAC address). Just ping again.

Why TTL 125 and 126? A PT PC starts replies at TTL 128 and **every router takes 1 off**. PC1 to PC3 crosses R1, R2 and R3, so 128 − 3 = 125. PC1 to PC2 crosses R1 and R2, so 128 − 2 = 126.

Bonus (nice screenshot): PC1 → `tracert 192.168.3.10` 📸. It should show:
```
  1   0 ms      0 ms      0 ms      192.168.1.1
  2   0 ms      0 ms      0 ms      10.0.12.2
  3   0 ms      0 ms      0 ms      10.0.23.2
  4   0 ms      0 ms      0 ms      192.168.3.10
```
That's R1, then R2, then R3, then PC3. Save the .pkt (**Ctrl+S**).

### Sample inputs (quick checklist)

| On | Type | Expected result |
|---|---|---|
| Any router | `show ip interface brief` | Used ports **up / up** with the right IPs |
| PC1 (before RIP) | `ping 192.168.1.1` / `ping 192.168.3.10` | Success / **Fail** |
| R1 | `show ip protocols` | send/receive version 2, summarization not in effect, networks 10.0.0.0 and 192.168.1.0, source 10.0.12.2 |
| R1 | `show ip route` | `R 192.168.2.0/24 [120/1]`, `R 10.0.23.0/30 [120/1]`, `R 192.168.3.0/24 [120/2]`, all via 10.0.12.2 |
| R2 | `show ip route` | `R 192.168.1.0/24 [120/1]` and `R 192.168.3.0/24 [120/1]` |
| PC1 | `ping 192.168.2.10` | Replies, TTL=126 |
| PC1 | `ping 192.168.3.10` | Replies, TTL=125 |
| PC1 | `tracert 192.168.3.10` | 192.168.1.1 → 10.0.12.2 → 10.0.23.2 → 192.168.3.10 |

### Optional: show RIP updates live (only if the examiner asks)

R1# `debug ip rip`, wait about 30 s (or Fast Forward), then **`undebug all`**. It should show something like:
```
RIP: sending  v2 update to 224.0.0.9 via GigabitEthernet0/0 (10.0.12.1)
RIP: build update entries
      192.168.1.0/24 via 0.0.0.0, metric 1, tag 0
RIP: received v2 update from 10.0.12.2 on GigabitEthernet0/0
      10.0.23.0/30 via 0.0.0.0 in 1 hops
      192.168.2.0/24 via 0.0.0.0 in 1 hops
      192.168.3.0/24 via 0.0.0.0 in 2 hops
```
Point out **split horizon**: R1 only tells R2 about its own LAN. It doesn't send back the routes it learned from R2.

### Optional: show what happens if a link goes down (only if the examiner asks)

There is only one path in a line, so there is no backup route. But you can show RIP removes the dead route by itself.

1. On R2:
   ```
   configure terminal
   interface gigabitEthernet 0/1
   shutdown
   end
   ```
2. R1# `show ip route`. The routes to **192.168.3.0 and 10.0.23.0 go away** (R2 sends a quick update saying they're unreachable). 192.168.2.0 is still there. If they're still listed, press Fast Forward and check again; you may briefly see "possibly down". 📸
3. PC1 → `ping 192.168.2.10` still **works**. PC1 → `ping 192.168.3.10` now **fails**.
4. Bring it back on R2: `configure terminal`, `interface gigabitEthernet 0/1`, `no shutdown`, `end`. The routes return at the next updates (up to ~60 s, Fast Forward).

The point: nobody edited R1, but R1's table changed by itself. **That is dynamic routing.**

### What to say to the examiner

> "Same network as the OSPF experiment: three 2911 routers in a line, each with one PC. First I set the interface IPs with `no shutdown` and checked `show ip interface brief`. Before RIP, PC1 could ping its gateway but not PC3, because R1 had no route to that LAN. Then on every router I typed `router rip`, `version 2`, `no auto-summary`, `network 10.0.0.0` for both links, and its own LAN. RIP is distance vector: every 30 seconds each router sends its table to its neighbors, and they add one hop. Version 2 sends the subnet mask, and no auto-summary keeps the real /30 subnets. Now R1 shows R routes, like 192.168.3.0 at 2 hops via R2, and all PCs can ping each other. PC1 to PC3 shows TTL 125 because it crosses three routers."

### If something goes wrong

| Problem | Fix |
|---|---|
| Links still red | Forgot `no shutdown`, or only one end is configured. Do `no shutdown` on **both** ends. Check `show ip interface brief`. |
| Link red even after `no shutdown` on both ends | Wrong cable or wrong port. Delete the cable and redo it with Copper Cross-Over and the exact ports from the table. |
| PC1 can't even ping 192.168.1.1 | PC IP or mask typo, or R1 G0/1 not configured / shut. |
| PC pings its gateway but not other LANs (after RIP) | PC **default gateway missing or wrong** (check `ipconfig`), or RIP hasn't converged yet (Fast Forward). |
| No R routes at all | Not waited long enough, or `network` lines missing. Fast Forward; check `show ip protocols`. |
| Only some routes | One router is missing `network 10.0.0.0` or its LAN line. Check every router. |
| Routes show as `10.0.0.0/8` instead of /30 | **Forgot `no auto-summary`** on a router. Add it on all three. |
| `show ip protocols` says "send version 1" | **Forgot `version 2`** on that router. Add it under `router rip`. |
| Typed a mask after `network` (e.g. `network 10.0.0.0 255.0.0.0`) | RIP doesn't take one. Type just `network 10.0.0.0`. |
| First ping 1–2 timeouts | ARP. Ping again. |
| Screen flooded with RIP messages | `debug` still on. Type `undebug all` (or `u all`). |
| CLI freezes on "Translating..." | A typo was treated as a hostname. Press Ctrl+Shift+6 and wait. |
| Setup dialog on boot | Fresh router. Type `no`. |
| Pasted block ran only partly | PT's CLI can't keep up with long pastes. Paste smaller chunks, then check with `show running-config`. |
| PT asks for a NetAcad login | Use "Guest login" / skip if offered, or log in. Ask the lab assistant if neither works. |

GUI fallback: Router → **Config** tab → Routing → **RIP** → type a network → Add. It makes RIPv1 with auto-summary, so still add `version 2` and `no auto-summary` in the CLI.

---

## 3. Important points / likely questions for this practical

- **What kind of protocol is RIP?** RIP is a **distance-vector** protocol. Each router only knows **how far** a network is (hops) and **which neighbor** to send to; it never sees the full map.
- **Why did PC1 → PC3 fail before RIP?** A router only knows the networks **plugged directly into it**. R1 had no route to 192.168.3.0.
- **Metric and limit?** RIP measures paths by **hop count**, the number of routers to cross. The **maximum is 15**; **16 means "unreachable"**.
- **Timers?** Every **30 s** each router sends its full table. No news for **180 s** → route marked unreachable. **Hold-down 180 s**, then deleted after **240 s**.
- **What does `[120/2]` mean?** **120 is RIP's administrative distance** (how much the router trusts RIP). **2 is the hop count**: two routers to cross (R2, R3).
- **Why `version 2`?** Because **RIPv2 sends the subnet mask with each route**, so our /30 links work. RIPv1 doesn't send the mask.
- **Why `no auto-summary`?** Without it, RIP **squashes subnets into one class-based network**, like 10.0.0.0/8. `no auto-summary` makes it **send the real subnets**.
- **Why just `network 10.0.0.0`?** RIP's network command is **classful**, no mask. 10.x is class A, so **one line covers both of our 10.x links**.
- **Split horizon?** **A router never advertises a route back to the neighbor it learned it from.** This stops two routers fooling each other in a loop.
- **Why TTL 125 from PC1 to PC3?** The PC starts at 128 and **each router subtracts 1**. Three routers, so **125**.

---

## 4. The idea in plain English

We use **exactly the same network and addresses as Experiment 8 (OSPF)**, so you only learn one topology. Three routers in a line: R1 — R2 — R3, each with a PC. Only the routing protocol changes.

RIP works like gossip between neighbors. Every 30 seconds each router turns to the routers next to it and reads out its whole routing table: "I can reach 192.168.3.0 in 0 hops, 10.0.23.0 in 0 hops...". The neighbor hears this, **adds 1 hop** (because it has to go through the speaker), and writes it down if it's better than what it had.

Follow the news about PC3's LAN (192.168.3.0):
1. R3 tells R2: "192.168.3.0, I'm on it." R2 writes **1 hop via R3**.
2. Next round, R2 tells R1: "192.168.3.0, 1 hop." R1 adds one and writes **2 hops via R2**.

That's why R1 shows `[120/2]` for 192.168.3.0, and why RIP takes up to a minute here: the news moves one router per round. Nobody sees the whole map. Each router only knows the **distance** (hops) and the **direction** (which neighbor). That's **distance vector**.

```
             10.0.12.0/30                10.0.23.0/30
  +----+ G0/0 .1      .2 G0/0 +----+ G0/1 .1      .2 G0/0 +----+
  | R1 |----------------------| R2 |----------------------| R3 |
  +----+                      +----+                      +----+
    | G0/1 192.168.1.1          | G0/2 192.168.2.1          | G0/1 192.168.3.1
    |                           |                           |
    | Fa0                       | Fa0                       | Fa0
   PC1 192.168.1.10            PC2 192.168.2.10             PC3 192.168.3.10
   GW 192.168.1.1              GW 192.168.2.1               GW 192.168.3.1
```

Hops seen from R1: 192.168.2.0 and 10.0.23.0 are **1 hop** (behind R2), 192.168.3.0 is **2 hops** (behind R2 and R3).

Easy way to remember the ports: on each /30 link, the **left** router gets **.1** and the **right** router gets **.2**. R2 uses G0/0 to the left (R1), G0/1 to the right (R3), and G0/2 for its PC.

---

## 5. Theory you need

**Distance vector + Bellman-Ford.** Each router keeps, for every network, the best (distance, next hop). When neighbor N says "I reach X in d hops", the router computes d + 1 and keeps the smallest over all neighbors: D(X) = min over neighbors N of { 1 + D_N(X) }.

**Metric = hop count.** Number of routers to cross. Directly connected = 0; a neighbor's network = 1. **Maximum 15 hops; 16 = unreachable.**

**Timers.**

| Timer | Value | Meaning |
|---|---|---|
| Update | 30 s | send the full table to neighbors |
| Invalid | 180 s | no update heard for a route → mark it unreachable (metric 16) |
| Hold-down | 180 s | ignore worse news about a route that just went bad (stops flapping) |
| Flush | 240 s | delete the route from the table |

**Count to infinity (the classic problem).** Our line: R1 - R2 - R3, and PC3's LAN dies. R3 removes it. But before R3 tells R2, R2 sends its normal update to R3: "I reach 192.168.3.0 in 1 hop" (which it actually learned from R3). R3 believes it: "OK, 2 hops via R2". Then R2 hears 2, updates to 3. They keep bouncing, adding one each round, until both reach 16 = unreachable. Fixes:
- **Split horizon:** never advertise a route back out of the port you learned it on. R2 won't tell R3 about R3's own LAN.
- **Route poisoning / poison reverse:** when a route dies, advertise it at once with metric 16 ("unreachable").
- **Hold-down timers** and **triggered updates** (send at once on a change instead of waiting 30 s).

**RIPv1 vs RIPv2.**

| | RIPv1 | RIPv2 |
|---|---|---|
| Subnet mask in updates | No (classful) | Yes (classless) |
| Updates sent to | Broadcast 255.255.255.255 | Multicast 224.0.0.9 |
| Authentication | No | Yes |
| Auto-summary | Always | On by default, can turn off |

Both use UDP port 520.

**Auto-summary.** By default RIP shrinks subnets to their class boundary when sending them into a different main network. For example, 10.0.12.0/30 sent out of R1's 192.168.1.x port becomes "10.0.0.0/8". That can send traffic to the wrong place. `no auto-summary` sends the real subnets.

**Why `network` is classful.** RIP's `network` takes the **main (classful) network number, no mask**. `network 10.0.0.0` turns RIP on for every 10.x.x.x interface, so both /30 links in one line. `network 192.168.1.0` covers the LAN. Even if you type `network 10.0.12.0`, IOS saves it as `10.0.0.0`.

**Administrative distance (AD).** If two sources give a route to the same network, the router trusts the lower AD.

| Source | AD |
|---|---|
| Connected | 0 |
| Static | 1 |
| EIGRP | 90 |
| OSPF | 110 |
| RIP | 120 |

So if you ran both RIP and OSPF, the OSPF routes would win.

---

## 6. Solution (all configs in one place, with comments)

Same commands as section 2, merged per router, with `!` comments. (Don't paste the comments; use the blocks in section 2.)

### 6.1 R1
```
enable
configure terminal
hostname R1
interface gigabitEthernet 0/0
ip address 10.0.12.1 255.255.255.252     ! link to R2 (/30)
no shutdown
exit
interface gigabitEthernet 0/1
ip address 192.168.1.1 255.255.255.0     ! LAN, gateway for PC1
no shutdown
exit
router rip                                ! start RIP
version 2                                 ! send subnet masks
no auto-summary                           ! send real subnets, not 10.0.0.0/8
network 10.0.0.0                          ! all 10.x links (classful, no mask)
network 192.168.1.0                       ! PC1's LAN
exit
end
```

### 6.2 R2
```
enable
configure terminal
hostname R2
interface gigabitEthernet 0/0
ip address 10.0.12.2 255.255.255.252     ! link to R1
no shutdown
exit
interface gigabitEthernet 0/1
ip address 10.0.23.1 255.255.255.252     ! link to R3
no shutdown
exit
interface gigabitEthernet 0/2
ip address 192.168.2.1 255.255.255.0     ! LAN, gateway for PC2
no shutdown
exit
router rip
version 2
no auto-summary
network 10.0.0.0                          ! covers BOTH links (10.0.12.x and 10.0.23.x)
network 192.168.2.0                       ! PC2's LAN
exit
end
```

### 6.3 R3
```
enable
configure terminal
hostname R3
interface gigabitEthernet 0/0
ip address 10.0.23.2 255.255.255.252     ! link to R2
no shutdown
exit
interface gigabitEthernet 0/1
ip address 192.168.3.1 255.255.255.0     ! LAN, gateway for PC3
no shutdown
exit
router rip
version 2
no auto-summary
network 10.0.0.0                          ! link to R2
network 192.168.3.0                       ! PC3's LAN
exit
end
```

Optional, to keep the config after a reload: `copy running-config startup-config` (or `write memory`) at the `#` prompt.

**Extra, only if the examiner asks:** stop RIP updates going to the PC with `passive-interface gigabitEthernet 0/1` under `router rip` (R1). The LAN is still advertised.

---

## 7. Verify (expected outputs)

Exact spacing and timers will differ a little; these should look like what you see.

**R2# show ip route rip**
```
R    192.168.1.0/24 [120/1] via 10.0.12.1, 00:00:14, GigabitEthernet0/0
R    192.168.3.0/24 [120/1] via 10.0.23.2, 00:00:09, GigabitEthernet0/1
```
R2 is in the middle, so both outer LANs are 1 hop away.

**R3# show ip route rip**
```
     10.0.0.0/8 is variably subnetted, 3 subnets, 2 masks
R       10.0.12.0/30 [120/1] via 10.0.23.1, 00:00:09, GigabitEthernet0/0
R    192.168.1.0/24 [120/2] via 10.0.23.1, 00:00:09, GigabitEthernet0/0
R    192.168.2.0/24 [120/1] via 10.0.23.1, 00:00:09, GigabitEthernet0/0
```
It's the mirror image of R1.

**R2# show ip protocols** (only the bottom part differs from R1)
```
Routing for Networks:
        10.0.0.0
        192.168.2.0
Routing Information Sources:
        Gateway         Distance      Last Update
        10.0.12.1            120      00:00:14
        10.0.23.2            120      00:00:09
```

**PC1 → PC3:**
```
C:\>ping 192.168.3.10

Pinging 192.168.3.10 with 32 bytes of data:

Request timed out.
Reply from 192.168.3.10: bytes=32 time<1ms TTL=125
Reply from 192.168.3.10: bytes=32 time<1ms TTL=125
Reply from 192.168.3.10: bytes=32 time<1ms TTL=125
```
The first "Request timed out" may or may not appear (ARP). TTL=125 = three routers crossed.

---

## 8. RIP vs OSPF

| | RIP (v2) | OSPF (v2) |
|---|---|---|
| Type | Distance vector | Link state |
| Algorithm | Bellman-Ford | Dijkstra (SPF) |
| Metric | Hop count | Cost (based on bandwidth) |
| Max size | 15 hops (16 = unreachable) | No hop limit |
| Updates | Full table every 30 s | Hellos every 10 s, LSAs only on change |
| Convergence | Slow | Fast |
| Knows | Only what neighbors say | Full map of the area |
| Admin distance | 120 | 110 |
| `network` command | Classful, no mask | Network + wildcard + area |
| R1 → PC3's LAN in this lab | `[120/2]` (2 hops) | `[110/3]` (cost 3) |
| Transport | UDP 520, multicast 224.0.0.9 | IP protocol 89, multicast 224.0.0.5 / .6 |
| Best for | Small simple networks | Medium to large networks |

Why 2 in RIP but 3 in OSPF for the same path? **RIP counts routers to cross** (R2, R3 = 2). **OSPF adds up link costs** going out of R1, R2 and R3 (1 + 1 + 1 = 3).

---

## 9. Viva questions

1. **What is RIP?** RIP means **Routing Information Protocol**. It is a **distance-vector protocol** that picks paths by **hop count**, the number of routers to cross.
2. **Why is it called distance vector?** For each network a router stores only a **distance** (hops) and a **vector**, meaning the direction (which neighbor). It **never sees the full map**.
3. **What is RIP's metric and its limit?** **Hop count.** The **maximum is 15**; **16 means unreachable**, so RIP suits only small networks.
4. **How often does RIP send updates?** **Every 30 seconds, each router sends its whole routing table** to its neighbors, even if nothing changed.
5. **Name the RIP timers.** **Update 30 s, invalid 180 s, hold-down 180 s, flush 240 s.**
6. **Why `version 2`?** **RIPv2 sends the subnet mask with each route**, so our /30 links are learned correctly. RIPv1 doesn't send the mask.
7. **RIPv1 vs RIPv2?** The key difference: **v2 sends the subnet mask, v1 doesn't.** v2 also uses **multicast 224.0.0.9** instead of broadcast, and supports passwords.
8. **Why `no auto-summary`?** Without it, RIP **merges subnets into one class-based network**, like 10.0.0.0/8. **`no auto-summary` makes RIP send the real subnets.**
9. **Why does `network` take no mask in RIP?** RIP's network command is **classful**: it only takes the main network. **`network 10.0.0.0` turns RIP on for every 10.x interface.**
10. **Why does R2 still have only two network lines?** R2 has **two 10.x links, but `network 10.0.0.0` covers both**. The second line is its LAN.
11. **What does `[120/2]` mean?** **120 is RIP's administrative distance** and **2 is the hop count**. From R1, PC3's LAN is behind R2 and R3, so 2 hops.
12. **What is administrative distance?** It is **how much a router trusts a route source; lower wins**. Connected 0, static 1, **OSPF 110, RIP 120**.
13. **If both RIP and OSPF know a route, which is used?** **OSPF**, because **110 is lower than 120**.
14. **What is count to infinity?** When a network dies, **two routers can keep telling each other they can still reach it**, adding 1 hop each round, until they reach **16**.
15. **What is split horizon?** **A router never advertises a route back out of the port it learned it from.** This stops the count-to-infinity loop.
16. **What is route poisoning?** When a network dies, the router **advertises it at once with 16 hops**, meaning "unreachable", instead of just going quiet.
17. **What is Bellman-Ford here?** It's the rule: **"my distance = my neighbor's distance + 1"**, keeping the smallest. R2 says 1 hop to 192.168.3.0, so R1 writes 2.
18. **What port does RIP use?** **UDP port 520.**
19. **Why is RIP slow to converge?** "Converge" means all routers agree after a change. RIP **waits for the 30-second updates**, and news moves **one router per round**.
20. **Why did PC1 → PC3 fail before RIP?** A router only knows its **directly connected networks**. R1 had **no route to 192.168.3.0**.
21. **Why is the TTL 125 from PC1 to PC3?** The PC starts at 128 and **each router takes off 1**. Three routers crossed, so **128 − 3 = 125**.
22. **1 hop over a slow link vs 2 hops over fast links: which does RIP pick?** **The slow 1-hop path**, because RIP **only counts routers, not speed**. OSPF would pick the fast one.
23. **What happens if you shut R2's link to R3?** R1 **loses the routes to 192.168.3.0 and 10.0.23.0**. PC1 can still reach PC2 but **not PC3**, because a line has no backup path.
24. **Which cable did you use and why?** **Copper cross-over**, because router-to-router and router-to-PC are **like devices**. Gigabit ports can also auto-adjust, so straight-through often works too.
