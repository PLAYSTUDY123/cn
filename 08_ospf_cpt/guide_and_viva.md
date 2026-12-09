# Experiment 8: Dynamic Routing Deployment via Single-Area OSPFv2

**Contents**
1. Aim
2. How to perform the practical
3. Important points / likely questions
4. The idea in plain English
5. Theory you need
6. Solution (all configs in one place, with comments)
7. Verify (expected outputs)
8. RIP vs OSPF (useful for both experiments)
9. Viva questions

---

## 1. Aim

Dynamic Routing Deployment via Single-Area OSPFv2.

---

## 2. How to perform the practical

**Tools:** Cisco Packet Tracer only (same on Windows and Mac; the lab PCs are Windows).
**Devices needed:** 3 routers (**2911**) and 3 PCs. **No switches**: each PC plugs straight into its router.

### Topology at a glance

![Topology](images/01-topology.png)

Three routers in a **straight line** (R1 — R2 — R3), each with one PC hanging below it. In this picture the links are **red** because it was taken before `no shutdown`. They turn **green** once both ends of a link have an IP and `no shutdown`.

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

Put R1, R2, R3 in a row and one PC under each router, like the picture. To rename: click the device → **Config** tab → Display Name (this only changes the label; the CLI `hostname` comes later).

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
4. If paste doesn't work, type it. Short forms work: `en`, `conf t`, `int g0/0`, `ip add`, `no sh`.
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

### Step 5: Check the interfaces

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

### Step 6: Test connectivity BEFORE OSPF

PC1 → **Desktop** → **Command Prompt**:
```
ping 192.168.1.1
ping 192.168.3.10
```

| Ping | Result | Why |
|---|---|---|
| `ping 192.168.1.1` (R1, PC1's gateway) | **Success** | Same LAN, directly connected |
| `ping 192.168.3.10` (PC3) | **Fail** | R1 has no route to 192.168.3.0 yet |

The fail should look like `Request timed out.` or `Reply from 192.168.1.1: Destination host unreachable.` Both mean the same thing: no route. 📸 Take this screenshot. It is the "before" proof that we need a routing protocol.

### Step 7: Configure single-area OSPFv2

Syntax:
```
router ospf <process-id>
network <network-address> <wildcard-mask> area <area-id>
```
- Process ID: **1**
- Area ID: **0** (the backbone; single-area means everything is in area 0)
- Wildcard mask = **255.255.255.255 − subnet mask**

| Prefix | Subnet mask | Wildcard mask |
|---|---|---|
| /24 | 255.255.255.0 | 0.0.0.255 |
| /30 | 255.255.255.252 | 0.0.0.3 |

Rule: each router gets one `network` line for **every network directly connected to it**.

**R1**
```
enable
configure terminal
router ospf 1
network 10.0.12.0 0.0.0.3 area 0
network 192.168.1.0 0.0.0.255 area 0
exit
end
```

**R2**
```
enable
configure terminal
router ospf 1
network 10.0.12.0 0.0.0.3 area 0
network 10.0.23.0 0.0.0.3 area 0
network 192.168.2.0 0.0.0.255 area 0
exit
end
```

**R3**
```
enable
configure terminal
router ospf 1
network 10.0.23.0 0.0.0.3 area 0
network 192.168.3.0 0.0.0.255 area 0
exit
end
```

When two neighbors finish syncing you'll see a message like:
```
%OSPF-5-ADJCHG: Process 1, Nbr 192.168.2.1 on GigabitEthernet0/0 from LOADING to FULL, Loading Done
```
That means they are now OSPF neighbors. This can take **30–40 seconds**. Press **Fast Forward Time** a few times to speed it up.

### Step 8: Verify OSPF neighbors

On each router:
```
show ip ospf neighbor
```
| Router | Neighbors expected |
|---|---|
| R1 | 1 neighbor (R2), on G0/0 |
| R2 | 2 neighbors (R1 on G0/0, R3 on G0/1) |
| R3 | 1 neighbor (R2), on G0/0 |

R2 should look like this (📸):
```
Neighbor ID     Pri   State           Dead Time   Address         Interface
192.168.1.1       1   FULL/BDR        00:00:33    10.0.12.1       GigabitEthernet0/0
192.168.3.1       1   FULL/DR         00:00:31    10.0.23.2       GigabitEthernet0/1
```
**FULL** is what matters. DR or BDR depends on who started first, so yours may differ. The Neighbor ID is the neighbor's **router ID**. We didn't set one, so each router uses its highest IP, which is its LAN IP (R1 = 192.168.1.1, R2 = 192.168.2.1, R3 = 192.168.3.1).

### Step 9: Check the routing tables

On each router:
```
show ip route
show ip route ospf
```
`show ip route ospf` shows only the OSPF routes (the ones marked **O**).

R1 `show ip route` should look like this (📸):
```
Gateway of last resort is not set

     10.0.0.0/8 is variably subnetted, 3 subnets, 2 masks
C       10.0.12.0/30 is directly connected, GigabitEthernet0/0
L       10.0.12.1/32 is directly connected, GigabitEthernet0/0
O       10.0.23.0/30 [110/2] via 10.0.12.2, 00:01:05, GigabitEthernet0/0
     192.168.1.0/24 is variably subnetted, 2 subnets, 2 masks
C       192.168.1.0/24 is directly connected, GigabitEthernet0/1
L       192.168.1.1/32 is directly connected, GigabitEthernet0/1
O    192.168.2.0/24 [110/2] via 10.0.12.2, 00:01:05, GigabitEthernet0/0
O    192.168.3.0/24 [110/3] via 10.0.12.2, 00:00:40, GigabitEthernet0/0
```
- **C** = directly connected, **L** = the router's own IP, **O** = learned by OSPF.
- Everything R1 learns goes **via 10.0.12.2** (R2), because R2 is R1's only neighbor.
- `[110/3]` to PC3's LAN: 110 is OSPF's administrative distance, 3 is the cost (three Gigabit links, cost 1 each).

The O routes on each router:

| Router | O routes |
|---|---|
| R1 | 10.0.23.0/30 [110/2], 192.168.2.0/24 [110/2], 192.168.3.0/24 [110/3], all via 10.0.12.2 |
| R2 | 192.168.1.0/24 [110/2] via 10.0.12.1, 192.168.3.0/24 [110/2] via 10.0.23.2 |
| R3 | 10.0.12.0/30 [110/2], 192.168.2.0/24 [110/2], 192.168.1.0/24 [110/3], all via 10.0.23.1 |

### Step 10: Test final connectivity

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
| PC1 (before OSPF) | `ping 192.168.1.1` / `ping 192.168.3.10` | Success / **Fail** |
| R1, R3 | `show ip ospf neighbor` | 1 neighbor each, state **FULL** |
| R2 | `show ip ospf neighbor` | 2 neighbors, both **FULL** |
| R1 | `show ip route ospf` | `O 192.168.2.0/24 [110/2]`, `O 10.0.23.0/30 [110/2]`, `O 192.168.3.0/24 [110/3]`, all via 10.0.12.2 |
| PC1 | `ping 192.168.2.10` | Replies, TTL=126 |
| PC1 | `ping 192.168.3.10` | Replies, TTL=125 |
| PC1 | `tracert 192.168.3.10` | 192.168.1.1 → 10.0.12.2 → 10.0.23.2 → 192.168.3.10 |

### Optional: show what happens if a link goes down (only if the examiner asks)

There is only one path in a line, so there is no backup route. But you can show that OSPF notices the break by itself.

1. On R2:
   ```
   configure terminal
   interface gigabitEthernet 0/1
   shutdown
   end
   ```
   You'll see a message like `%OSPF-5-ADJCHG: ... Nbr 192.168.3.1 on GigabitEthernet0/1 from FULL to DOWN`.
2. R1# `show ip route ospf`. The routes to **192.168.3.0 and 10.0.23.0 disappear**. 192.168.2.0 is still there. 📸
3. PC1 → `ping 192.168.2.10` still **works**. PC1 → `ping 192.168.3.10` now **fails**.
4. Bring it back on R2: `configure terminal`, `interface gigabitEthernet 0/1`, `no shutdown`, `end`. After about 40 s (Fast Forward) the neighbor is FULL again and the routes come back.

The point: nobody edited R1, but R1's table changed by itself. **That is dynamic routing.**

### What to say to the examiner

> "I built three 2911 routers in a line, each with one PC. The two router links are /30 networks, 10.0.12.0 and 10.0.23.0, and each PC has its own /24 LAN with the router as gateway. First I set the IPs and did `no shutdown`, and checked `show ip interface brief`. Before OSPF, PC1 could ping its gateway but not PC3, because R1 had no route to that LAN. Then I turned on OSPF process 1 on every router and added a `network` line with a wildcard mask for each directly connected network, all in area 0. The routers send hellos, become FULL neighbors, share their link information, and each one runs Dijkstra to find the lowest-cost path. Now R1 shows O routes, like 192.168.3.0 with cost 3 via R2, and all PCs can ping each other. PC1 to PC3 shows TTL 125 because it crosses three routers."

### If something goes wrong

| Problem | Fix |
|---|---|
| Links still red | Forgot `no shutdown`, or only one end is configured. Do `no shutdown` on **both** ends. Check `show ip interface brief`. |
| Link red even after `no shutdown` on both ends | Wrong cable or wrong port. Delete the cable and redo it with Copper Cross-Over and the exact ports from the table. |
| Ports used don't match the table | Hover over the cable ends to see the ports. Redo the cable, or change the config to match. |
| PC1 can't even ping 192.168.1.1 | PC IP or mask typo, or R1 G0/1 not configured / shut. |
| PC pings its gateway but not other LANs (after OSPF) | PC **default gateway missing or wrong** (check `ipconfig`), or OSPF hasn't converged yet (Fast Forward). |
| No OSPF neighbor | **Wrong wildcard** (use 0.0.0.3 for /30, 0.0.0.255 for /24), wrong network address, or different area. Check `show ip protocols`. |
| Neighbor FULL but one LAN missing from the routes | That router's `network 192.168.x.0 0.0.0.255 area 0` line is missing. |
| Used the subnet mask instead of the wildcard (e.g. `0.0.0.255` vs `255.255.255.0`) | Remove it with `no network ...` under `router ospf 1`, then type the right one. |
| Neighbors take long to appear | Normal, up to ~40 s. Press **Fast Forward Time**. |
| First ping 1–2 timeouts | ARP. Ping again. |
| CLI freezes on "Translating..." | A typo was treated as a hostname. Press Ctrl+Shift+6 and wait. |
| Setup dialog on boot | Fresh router. Type `no`. |
| Pasted block ran only partly | PT's CLI can't keep up with long pastes. Paste smaller chunks, then check with `show running-config`. |
| PT asks for a NetAcad login | Use "Guest login" / skip if offered, or log in. Ask the lab assistant if neither works. |

Handy: `do show ip route` works from inside config mode. Short forms: `sh ip int br`, `sh ip os nei`, `sh ip ro`.

---

## 3. Important points / likely questions for this practical

- **What kind of protocol is OSPF?** OSPF is a **link-state** protocol. That means **every router gets the full map of the network** and works out the shortest path by itself, using Dijkstra's algorithm.
- **Why did PC1 → PC3 fail before OSPF?** A router only knows the networks **plugged directly into it**. R1 had no route to 192.168.3.0, so it dropped the packet.
- **Hello and dead timers?** Every **10 seconds** a router sends a small "hello, I'm alive" message to its neighbors. If it hears nothing for **40 seconds** (the dead timer), it decides the neighbor is gone. **Both sides must use the same timers**, the same area and the same subnet, or they won't become neighbors.
- **What does `[110/3]` mean?** **110 is the administrative distance**, which is how much the router trusts OSPF (lower is more trusted). **3 is the cost**, the total "distance" of that path.
- **How is cost calculated?** **Cost = 100 Mbps ÷ link speed.** A Gigabit link should be 0.1, but cost can't go below 1, so **every link here costs 1**. R1 to PC3's LAN goes out three links (R1, R2, R3), so the cost is **3**.
- **Wildcard mask?** It's the **subnet mask flipped**: 255.255.255.255 minus the mask. So /24 becomes **0.0.0.255** and /30 becomes **0.0.0.3**. 0 means "must match", 255 means "anything".
- **Router ID?** It's the **name of the router inside OSPF**, written like an IP. We didn't set one, so each router took its **highest interface IP** (its LAN IP, e.g. R1 = 192.168.1.1).
- **Area 0?** **Area 0 is the backbone.** Single-area OSPF means **all routers are in area 0**.
- **Why /30 on router links?** A link between two routers **needs only 2 IP addresses**, and /30 gives exactly 2 usable ones, so **nothing is wasted**.
- **Why TTL 125 from PC1 to PC3?** The PC starts at 128 and **each router subtracts 1**. Three routers are crossed, so 128 − 3 = **125**.

---

## 4. The idea in plain English

Three college campuses, each with its own router and its own LAN: R1 has 192.168.1.0, R2 has 192.168.2.0, R3 has 192.168.3.0. The routers are wired in a **line**: R1 to R2, and R2 to R3. R2 sits in the middle.

Out of the box, each router only knows the networks plugged directly into it. R1 has no idea 192.168.3.0 exists. That's why PC1 couldn't ping PC3 at first. We could type static routes on every router by hand, but that doesn't adapt when something changes. So we let the routers talk to each other with **OSPF**.

Here is the story of what OSPF does. As soon as you enable it, each router sends small **Hello** packets every 10 seconds out of every OSPF interface ("I'm here, anyone else?"). R1 and R2 hear each other and become **neighbors**. R2 and R3 do the same. Then they swap maps: each router describes its own links ("I have 192.168.1.0/24 and a link to R2, cost 1") in messages called **LSAs**. These are passed on to every router in the area, so after a short while **all three routers hold the same map** of the whole network. Each router then runs **Dijkstra's shortest path first** on that map, with itself at the centre, and puts the best paths into its routing table.

So R1 learns "192.168.3.0 is reachable via R2, cost 3" without anyone typing that route. If a link breaks, the routers notice (no more hellos), update the map, and recalculate on their own.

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

Easy way to remember the ports: on each /30 link, the **left** router gets **.1** and the **right** router gets **.2**. R2 uses G0/0 to the left (R1), G0/1 to the right (R3), and G0/2 for its PC.

---

## 5. Theory you need

**Static vs dynamic routing.** Static: you type every route by hand, no overhead, but no automatic recovery. Dynamic: routers exchange information and recompute routes when the network changes.

**Link state (OSPF) vs distance vector (RIP).** In distance vector, each router only tells its neighbors "I can reach X in N hops" (routing by rumour). In link state, each router tells **everyone** what its own links are, so every router has the full map and calculates paths itself.

**How OSPF works, in order:**
1. **Hello** packets every **10 s** on Ethernet (multicast **224.0.0.5**). If no hello for **40 s** (dead interval = 4 × hello), the neighbor is declared down. Hello/dead timers must **match** on both sides, plus same area and same subnet/mask, or they won't become neighbors.
2. **Neighbor states:** Down → Init → 2-Way → ExStart → Exchange → Loading → **Full**. FULL means the two maps are the same.
3. **LSAs** (Link State Advertisements) are the "map pieces". They are flooded through the area. Five OSPF packet types: Hello, DBD (database description), LSR (request), LSU (update), LSAck.
4. **SPF / Dijkstra:** each router builds a shortest-path tree from its map with itself as root.
5. Results go into the routing table marked **O**, administrative distance **110**.

**Cost (metric).** cost = reference bandwidth ÷ interface bandwidth, reference = **100 Mbps**. FastEthernet (100 Mbps) = 1, Ethernet (10 Mbps) = 10. GigabitEthernet would be 0.1, but cost can't go below 1, so it's also **1**. The cost of a route = sum of the **outgoing** interface costs along the path.

Worked out for R1:

| Destination | Path (outgoing interfaces) | Cost |
|---|---|---|
| 192.168.2.0/24 | R1 G0/0 (1) + R2 G0/2 (1) | **2** |
| 10.0.23.0/30 | R1 G0/0 (1) + R2 G0/1 (1) | **2** |
| 192.168.3.0/24 | R1 G0/0 (1) + R2 G0/1 (1) + R3 G0/1 (1) | **3** |

**Router ID.** A 32-bit number written like an IP that names the router in OSPF. Chosen as: (1) `router-id` command, else (2) highest loopback IP, else (3) highest active interface IP. We set none, so it's (3): the LAN IP on each router.

**Areas.** OSPF can split a big network into areas to keep the maps small. **Area 0 is the backbone**; every other area must connect to it. "Single-area" means everything is in area 0.

**DR/BDR.** On an Ethernet segment, routers elect a **Designated Router** and a **Backup DR**, so everyone syncs with the DR instead of with everyone else. Highest priority wins (default 1); tie → highest router ID. On our links there are only two routers, so one becomes DR and the other BDR.

**Wildcard mask.** The `network` command uses an inverted mask: 0 = "must match", 1 = "don't care". Wildcard = 255.255.255.255 − subnet mask.

| Subnet mask | Wildcard |
|---|---|
| 255.255.255.0 (/24) | 0.0.0.255 |
| 255.255.255.252 (/30) | 0.0.0.3 |
| 255.255.255.192 (/26) | 0.0.0.63 |
| 255.255.0.0 (/16) | 0.0.255.255 |

`network 10.0.12.0 0.0.0.3 area 0` means "any of my interfaces with an IP from 10.0.12.0 to 10.0.12.3: run OSPF on it, put it in area 0, and advertise its network".

**Why OSPF over RIP?** No 15-hop limit, fast convergence (sends changes at once, not every 30 s), cost based on link speed not hop count, supports subnets of different sizes, no routing loops (every router has the full map), areas for big networks, open standard.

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
router ospf 1                             ! start OSPF, process 1
network 10.0.12.0 0.0.0.3 area 0          ! link to R2
network 192.168.1.0 0.0.0.255 area 0      ! PC1's LAN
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
router ospf 1
network 10.0.12.0 0.0.0.3 area 0          ! link to R1
network 10.0.23.0 0.0.0.3 area 0          ! link to R3
network 192.168.2.0 0.0.0.255 area 0      ! PC2's LAN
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
router ospf 1
network 10.0.23.0 0.0.0.3 area 0          ! link to R2
network 192.168.3.0 0.0.0.255 area 0      ! PC3's LAN
exit
end
```

Optional, to keep the config after a reload: `copy running-config startup-config` (or `write memory`) at the `#` prompt.

**Extras, only if the examiner asks:**
- Set the router ID by hand: under `router ospf 1` type `router-id 1.1.1.1` (then `clear ip ospf process` at `#` and answer `yes`).
- Stop hellos going to the PC: under `router ospf 1` type `passive-interface gigabitEthernet 0/1` (R1). The LAN is still advertised.
- Make Gig and Fast costs different: `auto-cost reference-bandwidth 1000` under `router ospf 1` on **all** routers.

---

## 7. Verify (expected outputs)

Exact spacing and timers will differ a little; these should look like what you see.

**R1# show ip ospf neighbor**
```
Neighbor ID     Pri   State           Dead Time   Address         Interface
192.168.2.1       1   FULL/DR         00:00:35    10.0.12.2       GigabitEthernet0/0
```
**R3# show ip ospf neighbor**
```
Neighbor ID     Pri   State           Dead Time   Address         Interface
192.168.2.1       1   FULL/BDR        00:00:38    10.0.23.1       GigabitEthernet0/0
```
FULL is what matters; DR/BDR may be the other way round. Dead Time counts down from 40 and jumps back each hello (every 10 s).

**R2# show ip route ospf**
```
O    192.168.1.0/24 [110/2] via 10.0.12.1, 00:02:10, GigabitEthernet0/0
O    192.168.3.0/24 [110/2] via 10.0.23.2, 00:02:10, GigabitEthernet0/1
```
R2 is in the middle, so it reaches both outer LANs in cost 2.

**R3# show ip route ospf**
```
     10.0.0.0/8 is variably subnetted, 3 subnets, 2 masks
O       10.0.12.0/30 [110/2] via 10.0.23.1, 00:02:10, GigabitEthernet0/0
O    192.168.1.0/24 [110/3] via 10.0.23.1, 00:02:10, GigabitEthernet0/0
O    192.168.2.0/24 [110/2] via 10.0.23.1, 00:02:10, GigabitEthernet0/0
```
It's the mirror image of R1.

**R1# show ip protocols** (optional, good proof screen)
```
Routing Protocol is "ospf 1"
  Router ID 192.168.1.1
  Number of areas in this router is 1. 1 normal 0 stub 0 nssa
  Maximum path: 4
  Routing for Networks:
    10.0.12.0 0.0.0.3 area 0
    192.168.1.0 0.0.0.255 area 0
  Routing Information Sources:
    Gateway         Distance      Last Update
    192.168.1.1          110      00:03:01
    192.168.2.1          110      00:02:15
    192.168.3.1          110      00:02:12
  Distance: (default is 110)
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

## 8. RIP vs OSPF (useful for both experiments)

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

---

## 9. Viva questions

1. **What is OSPF?** OSPF means **Open Shortest Path First**. It is a **link-state routing protocol**: every router learns the full map and picks the **lowest-cost path**.
2. **Why "single-area"?** All our routers are in **one area, area 0** (the backbone). Big networks split into many areas; ours is small, so one is enough.
3. **Link state vs distance vector?** In **link state (OSPF), every router learns the full map** and works out paths itself. In **distance vector (RIP), a router only hears "I can reach X in N hops"** from its neighbors and trusts it.
4. **What algorithm does OSPF use?** **Dijkstra's shortest path first (SPF).** Each router puts itself at the root and finds the cheapest path to every network.
5. **What are the hello and dead timers?** **Hello = 10 s**, how often a router says "I'm alive". **Dead = 40 s**, how long it waits before calling the neighbor down. **They must match** on both routers.
6. **How is OSPF cost calculated?** **Cost = 100 Mbps ÷ link speed**, and the route cost is the **sum of the links** it goes out of. Gigabit gives 0.1, which is rounded up to 1.
7. **Why is R1's route to 192.168.3.0 cost 3?** The packet leaves through **three Gigabit links**: R1 to R2, R2 to R3, R3 to the LAN. **Each costs 1, so 1 + 1 + 1 = 3.**
8. **What is a wildcard mask?** It's the **subnet mask flipped**: 255.255.255.255 minus the mask. So /24 gives **0.0.0.255** and /30 gives **0.0.0.3**.
9. **What does the `network` command do in OSPF?** It means **"run OSPF on my interfaces in this range, put them in this area, and advertise them"**.
10. **Why does R1 have only two network lines but R2 has three?** Each router lists only its **directly connected networks**. R1 has 2 (one link, one LAN); R2 is in the middle, so it has **2 links + 1 LAN = 3**.
11. **What is the process ID in `router ospf 1`?** It's just a **local number on that router**. It **doesn't have to match** between routers; the area does.
12. **What is the router ID here?** It's the router's **name inside OSPF**. We didn't set one, so it's the **highest interface IP**, e.g. R1 = 192.168.1.1.
13. **What is area 0?** **Area 0 is the backbone area.** Every other area must connect to it.
14. **What are DR and BDR?** On an Ethernet link, routers elect a **Designated Router and a Backup**. Others sync with the DR only, which **cuts down traffic**.
15. **What is an LSA?** An **LSA is one piece of the map**: a router saying "these are my links and their costs". It is flooded to every router in the area.
16. **List the OSPF neighbor states.** **Down, Init, 2-Way, ExStart, Exchange, Loading, Full.** **Full** means both routers have the same map.
17. **What does `[110/2]` mean?** **110 is the administrative distance** (how much the router trusts OSPF) and **2 is the cost** of the path.
18. **What is administrative distance?** It is **how much a router trusts a route source; lower wins**. Connected 0, static 1, **OSPF 110, RIP 120**.
19. **Why did PC1 → PC3 fail before OSPF?** A router only knows its **directly connected networks**. R1 had **no route to 192.168.3.0**, so it dropped the packet.
20. **Why is the TTL 125 from PC1 to PC3?** The PC starts at 128 and **each router takes off 1**. Three routers are crossed, so **128 − 3 = 125**.
21. **What happens if you shut R2's link to R3?** R2 **loses R3 as a neighbor** and tells the others. The routes to **192.168.3.0 disappear**, so PC1 can still reach PC2 but **not PC3**, because a line has no backup path.
22. **Why /30 for router links?** A router-to-router link **needs only 2 IPs**. A /30 gives exactly **2 usable addresses**, so nothing is wasted.
23. **Which cable did you use and why?** **Copper cross-over**, because router-to-router and router-to-PC are **like devices** (both send on the same pins). Gigabit ports can also auto-adjust, so straight-through often works too.
