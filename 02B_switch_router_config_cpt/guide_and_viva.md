# Experiment 2B: Switch and Router Configuration, Switch Port Assignment

**Contents**
1. Aim
2. How to perform the practical
3. Important points / likely questions
4. The idea in plain English
5. Theory you need
6. Solution (all configs in one place)
7. Verify
8. Viva questions

---

## 1. Aim

Switch and Router Configuration using Cisco Packet Tracer and Switch Port Assignment.

---

## 2. How to perform the practical

This follows the class solution exactly.

**Tools:** Cisco Packet Tracer only.
**Devices needed:** 1 router (2911), 2 switches (2960), 4 PCs.

Menu names may differ a little between PT versions. Hover over an icon in the bottom-left box to see its name.

### Topology at a glance

Two small LANs joined by one router. PT shows the devices as Router0, Switch0, Switch1. Inside the CLI we rename them (hostname) to **R1**, **S1**, **S2**.

```
     LAN 1: 192.168.1.0/24                           LAN 2: 192.168.2.0/24

  PC0 .10       PC1 .11                            PC2 .10       PC3 .11
     | Fa0         | Fa0                              | Fa0         | Fa0
     |             |                                  |             |
   Fa0/1         Fa0/2                              Fa0/1         Fa0/2
  +---------------------+                          +---------------------+
  |  Switch0  (S1)      |                          |  Switch1  (S2)      |
  |  2960               |                          |  2960               |
  +---------------------+                          +---------------------+
           Gig0/1                                           Gig0/1
             |                                                |
             |  straight-through            straight-through  |
             |                                                |
           Gig0/0  192.168.1.1              192.168.2.1  Gig0/1
          +-------------------------------------------------------+
          |                 Router0  (R1)   2911                  |
          +-------------------------------------------------------+
```

| Source Device | Source Port | Destination Device | Destination Port |
|---|---|---|---|
| PC0 | Fa0 | Switch0 | Fa0/1 |
| PC1 | Fa0 | Switch0 | Fa0/2 |
| PC2 | Fa0 | Switch1 | Fa0/1 |
| PC3 | Fa0 | Switch1 | Fa0/2 |
| Switch0 | Gig0/1 | Router0 | Gig0/0 |
| Switch1 | Gig0/1 | Router0 | Gig0/1 |

All cables are **Copper Straight-Through**.

| Device | IP Address | Subnet Mask | Default Gateway |
|---|---|---|---|
| PC0 | 192.168.1.10 | 255.255.255.0 | 192.168.1.1 |
| PC1 | 192.168.1.11 | 255.255.255.0 | 192.168.1.1 |
| PC2 | 192.168.2.10 | 255.255.255.0 | 192.168.2.1 |
| PC3 | 192.168.2.11 | 255.255.255.0 | 192.168.2.1 |
| Router0 Gi0/0 | 192.168.1.1 | 255.255.255.0 | |
| Router0 Gi0/1 | 192.168.2.1 | 255.255.255.0 | |

Leave the DNS Server unchanged (blank).

### Step 1: Place the devices

The device box is at the **bottom-left**. Top row = category, row under it = sub-type, models appear in the box to the right. Drag each model onto the workspace.

| Device | Where to click | Model to drag | PT names it |
|---|---|---|---|
| Router | **Network Devices** → **Routers** | **2911** | Router0 |
| 2 switches | **Network Devices** → **Switches** | **2960** (2960-24TT) | Switch0, Switch1 |
| 4 PCs | **End Devices** → **End Devices** | **PC** (PC-PT) | PC0, PC1, PC2, PC3 |

Put Switch0 with PC0, PC1 on the left, Switch1 with PC2, PC3 on the right, Router0 in the middle (like the drawing).

### Step 2: Connect the cables (Step-1 Setup in the class PDF)

1. Bottom-left box → **Connections** (orange lightning bolt) → **Copper Straight-Through** (solid black line).
2. Click the first device → pick the port from the popup menu → click the second device → pick its port.
3. Do this for all 6 rows of the connections table. Pick the cable again for each one.

**Link lights:**
- The PC-to-switch links go **orange** first (switch port starting up, about 30 seconds), then **green**. Click **Fast Forward Time** (bottom bar, near the clock) to speed it up.
- The two links touching Router0 stay **red** on the router side. **That is expected**: router ports are switched off until you type `no shutdown` in Step 4.

### Step 3: IP addresses on the PCs (Step-2 IP Config in the class PDF)

1. Click **PC0** → **Desktop** tab → **IP Configuration** → keep **Static**.
2. Type IPv4 Address `192.168.1.10`. Click the Subnet Mask box: PT fills `255.255.255.0`.
3. Default Gateway: `192.168.1.1`. Leave DNS Server blank.
4. Close the window. Repeat for PC1, PC2, PC3 from the table.

The gateway is always **the router's IP in that PC's own LAN**.

### How to open the CLI on a router or switch

1. Click the device → **CLI** tab.
2. If you see `Would you like to enter the initial configuration dialog? [yes/no]:`, type **`no`** and press Enter. (Switches usually don't ask.)
3. Press Enter at `Press RETURN to get started!`. You now see `Router>` or `Switch>`.
4. Type the commands one per line and press Enter after each. To paste: click inside the CLI, then **Ctrl+V** (or the **Paste** button under the CLI window). Mac: Cmd+V.
5. Short forms work: `en`, `conf t`, `int g0/0`, `no sh`.
6. If the CLI gets stuck on "Translating...", press **Ctrl+Shift+6**.

### Step 4: Configure Router0 as R1 (Step-3 Router Config in the class PDF)

Router0 → CLI → `no` at the dialog → Enter → type:

```
enable
configure terminal
hostname R1
interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.0
no shutdown
exit
interface gigabitEthernet 0/1
ip address 192.168.2.1 255.255.255.0
no shutdown
exit
end
show ip interface brief
```

After each `no shutdown` you see `%LINK-5-CHANGED: Interface GigabitEthernet0/0, changed state to up` and `%LINEPROTO-5-UPDOWN: ... changed state to up`. The red router links turn green.

![Router0 CLI: R1 config and show ip interface brief](images/01-router-config.png)

`show ip interface brief` should show:

```
Interface              IP-Address      OK? Method Status                Protocol
GigabitEthernet0/0     192.168.1.1     YES manual up                    up
GigabitEthernet0/1     192.168.2.1     YES manual up                    up
GigabitEthernet0/2     unassigned      YES unset  administratively down down
Vlan1                  unassigned      YES unset  administratively down down
```

**Tip from the screenshot:** in the picture, Gi0/1 was first given `ip address 192.168.1.2 ...` by mistake. The router answered `% 192.168.1.0 overlaps with GigabitEthernet0/0`. That is because **each router port must be in a different network**. It was fixed by typing `ip address 192.168.2.1 255.255.255.0`. If you get this error, just type the correct line again.

📸 Screenshot the CLI showing `show ip interface brief` with both ports **up up**.

**Commands to remember (from the class PDF):**

| Command | Purpose |
|---|---|
| `enable` | Access advanced commands (`>` to `#`) |
| `configure terminal` | Enter configuration mode |
| `hostname R1` | Rename the router |
| `interface gigabitEthernet 0/0` | Select the router port |
| `ip address` | Assign an IP address to the port |
| `no shutdown` | Enable (switch on) the port |
| `exit` | Return to the previous mode |
| `end` | Exit configuration mode (back to `#`) |

### Step 5: Configure Switch0 as S1 (Step-4 in the class PDF)

Switch0 → CLI → Enter → type:

```
enable
configure terminal
hostname S1
interface fastEthernet 0/1
description PC0
switchport mode access
no shutdown
exit
interface fastEthernet 0/2
description PC1
switchport mode access
no shutdown
exit
interface gigabitEthernet 0/1
description Router-R1
switchport mode access
no shutdown
exit
end
show interfaces status
```

`show interfaces status` should look like a table with columns Port, Name, Status, Vlan, Duplex, Speed, Type. Fa0/1 shows name **PC0**, Fa0/2 **PC1**, Gig0/1 **Router-R1**, all **connected** in VLAN 1. The other ports show notconnect.

📸 Screenshot `show interfaces status`.

### Step 6: Configure Switch1 as S2 (Step-5 in the class PDF)

Switch1 → CLI → Enter → type:

```
enable
configure terminal
hostname S2
interface fastEthernet 0/1
description PC2
switchport mode access
no shutdown
exit
interface fastEthernet 0/2
description PC3
switchport mode access
no shutdown
exit
interface gigabitEthernet 0/1
description Router-R1
switchport mode access
no shutdown
exit
end
show interfaces status
```

Should look the same as S1 but with names PC2, PC3, Router-R1. 📸

### Step 7: Test connectivity (Step-6 in the class PDF)

PC0 → **Desktop** → **Command Prompt**, then type:

| Test | Type | Expected result |
|---|---|---|
| Same LAN (PC1) | `ping 192.168.1.11` | 4 replies, **TTL=128** |
| Router (own gateway) | `ping 192.168.1.1` | 4 replies (should be TTL=255, the router itself) |
| Different LAN (PC2) | `ping 192.168.2.10` | replies, **TTL=127**. First 1 or 2 may say `Request timed out` (ARP). Ping again. |
| Different LAN (PC3) | `ping 192.168.2.11` | replies, **TTL=127** |

📸 Screenshot the pings, especially one with TTL=128 and one with TTL=127 in the same window.

### Step 8: Check the MAC address table (Step-7 in the class PDF)

On Switch0 CLI (prompt `S1>` or `S1#`), type:

```
show mac address-table
```

![Switch0 (S1) MAC address table: router MAC on Gig0/1](images/02-switch0-mac-table.png)

On Switch1 CLI (`S2>`), type the same command (the screenshot used the short form `show mac-address`, which works too):

![Switch1 (S2) MAC address table: router MAC on Gig0/1](images/03-switch1-mac-table.png)

How to read it: columns **Vlan, Mac Address, Type, Ports**. In the screenshots each switch shows one entry, the **router's MAC on Gig0/1**, type DYNAMIC (S1 sees the MAC of R1's Gi0/0, S2 sees the MAC of R1's Gi0/1, so the last digits differ: e501 vs e502).

If you check right after pinging, the table should also show PC0 on Fa0/1 and PC1 on Fa0/2 (on S1), and PC2/PC3 on S2. The switch forgets a MAC after about 5 minutes of silence, so if a PC is missing, ping again and re-check.

**Note:** PC2's MAC never appears on S1. When the router forwards a packet into LAN 1, it puts **its own MAC** as the sender.

📸 Screenshot both tables.

### Sample inputs (what to test)

| On | Type | Expected result |
|---|---|---|
| PC0 → Command Prompt | `ping 192.168.1.11` | replies, TTL=128 |
| PC0 | `ping 192.168.1.1` | replies from the router |
| PC0 | `ping 192.168.2.10` | replies, TTL=127 |
| PC0 | `ping 192.168.2.11` | replies, TTL=127 |
| PC0 | `tracert 192.168.2.10` | 2 hops: 192.168.1.1, then 192.168.2.10 |
| R1# | `show ip interface brief` | Gi0/0 192.168.1.1 and Gi0/1 192.168.2.1, both **up up** |
| R1# | `show ip route` | two **C** lines: 192.168.1.0/24 and 192.168.2.0/24 |
| S1# | `show interfaces status` | Fa0/1 PC0, Fa0/2 PC1, Gig0/1 Router-R1, connected |
| S1# / S2# | `show mac address-table` | router MAC on Gig0/1 (plus PC MACs if pinged recently) |

### What to say to the examiner

> "There are two LANs, 192.168.1.0/24 and 192.168.2.0/24, joined by router R1. Router ports are off by default and have no IP, so I gave Gi0/0 192.168.1.1 and Gi0/1 192.168.2.1, which are the gateways of the two LANs, and turned them on with no shutdown. On switches S1 and S2 I gave each port a description, made them access ports, and turned them on. That is switch port assignment. Each PC has its LAN's router IP as the default gateway. Ping inside the LAN gives TTL 128; across the router it gives TTL 127, which proves one router was crossed. No routing protocol is needed because both networks are directly connected to R1. Finally, show mac address-table shows which MAC the switch learned on which port."

### If something goes wrong

| Problem | Fix |
|---|---|
| Router links stay red | Forgot `no shutdown`. `conf t`, `int g0/0`, `no shutdown` (same for g0/1). |
| Switch links stay orange | Port still starting. Wait about 30 seconds or click Fast Forward Time. |
| `% 192.168.1.0 overlaps with GigabitEthernet0/0` | You gave both router ports the same network. Gi0/1 must be `192.168.2.1`. |
| Same-LAN ping works, other-LAN ping fails | PC gateway missing or wrong. Gateway = router IP of that PC's LAN. |
| First ping has 1 or 2 timeouts | ARP. Ping again. |
| `% Invalid input detected` at `ip address` | Not inside an interface. Type `interface gigabitEthernet 0/0` first. |
| `% Invalid input` at `configure terminal` | You're at `>`. Type `enable` first. |
| CLI stuck on "Translating..." | A typo was treated as a hostname. Press Ctrl+Shift+6. |
| `% Ambiguous command` | Short form too short. Type more letters. |
| `show interfaces status` not accepted | Make sure you typed `end` first (prompt must be `S1#`). Or use `show ip interface brief` instead. |
| MAC table is empty or missing PCs | Entries expire after ~5 minutes. Ping again, then check. |
| Ctrl+V does nothing in the CLI | Click inside the CLI first, or use the **Paste** button under it. |
| Pasting a block drops lines | Paste smaller chunks (5 to 10 lines), or type them. |
| PT asks to log in to Cisco NetAcad | Use "Guest login" / skip if offered, or log in. Ask the lab assistant if neither works. |

Handy: `?` after any word lists the options (`show ?`); Tab completes words; `do show ip interface brief` works from inside config mode. No-CLI fallback for the router: Router0 → **Config** tab → GigabitEthernet0/0 → tick **On**, type IP and mask. Save the .pkt at the end (Ctrl+S; Mac: Cmd+S).

### Only if the examiner asks: passwords, banner and saving

Not in the class solution. On R1 (from `R1#`):

```
configure terminal
no ip domain-lookup
enable secret class
service password-encryption
banner motd #Authorized access only - R1#
line console 0
password cisco
login
exit
end
write memory
```

- `no ip domain-lookup`: a typo won't freeze the CLI with "Translating...".
- `enable secret class`: password to go from `>` to `#`, stored hashed.
- `line console 0` + `password cisco` + `login`: password for the console.
- `banner motd`: message shown when someone logs in.
- `write memory` (same as `copy running-config startup-config`): saves the config so it survives a reboot.

Same on S1/S2 (change R1 to S1/S2 in the banner). After this, reopening the CLI asks `Password:` → `cisco`, then `enable` asks → `class`.

Optional extras for the switches: shut unused ports (`interface range fastEthernet 0/3 - 24`, `shutdown`), and give a management IP (`interface vlan 1`, `ip address 192.168.1.2 255.255.255.0`, `no shutdown`, then `ip default-gateway 192.168.1.1`; on S2 use 192.168.2.2 and 192.168.2.1).

### Only if the examiner asks: switch port assignment with VLANs

On S1 (from `S1#`):

```
configure terminal
vlan 10
name LAB-A
exit
vlan 20
name GUEST
exit
interface range fastEthernet 0/1 - 2
switchport mode access
switchport access vlan 10
exit
interface gigabitEthernet 0/1
switchport access vlan 10
end
show vlan brief
```

📸 `show vlan brief` should show Fa0/1, Fa0/2, Gig0/1 under VLAN 10 (LAB-A). PC0 → `ping 192.168.2.10` still works, because PC0, PC1 and the router port are all in VLAN 10 together.

**Prove VLANs separate PCs:** move PC1 to VLAN 20:

```
configure terminal
interface fastEthernet 0/2
switchport access vlan 20
end
```

Now PC1 → `ping 192.168.1.10` (PC0, same switch, same subnet) **fails**. 📸 Put it back with `switchport access vlan 10` on Fa0/2.

**Port security (optional) on PC0's port:**

```
configure terminal
interface fastEthernet 0/1
switchport port-security
switchport port-security maximum 1
switchport port-security mac-address sticky
switchport port-security violation shutdown
end
show port-security interface fastEthernet 0/1
```

Only one MAC (PC0's) is allowed on Fa0/1. A different device there makes the port shut down (red). Fix: `shutdown` then `no shutdown` on that port.

---

## 3. Important points / likely questions for this practical

- **Why does the router need an IP on each port but the switch doesn't?** Because **each router port is the gateway (exit door) of a different network**, and PCs send their packets to that IP. A switch works with MAC addresses, so it needs an IP only for remote login.
- **Why `no shutdown`?** Because **router ports are off by default** ("administratively down"). `no shutdown` turns them on. The class also typed it on the switch ports to be safe, even though switch ports are on by default.
- **Why the `overlaps` error?** Because **two router ports can't be in the same network**. Gi0/0 is 192.168.1.x, so Gi0/1 must be a different network, 192.168.2.x.
- **CLI modes?** `>` is **user mode** (look only). `enable` takes you to `#` **privileged mode**. `configure terminal` takes you to `(config)#` to change settings, and `interface ...` goes into one port. `exit` goes back one step, `end` jumps back to `#`.
- **Hostname vs device name?** `hostname R1` changes the **name in the CLI prompt**. The label on the workspace stays Router0.
- **Why TTL 127 across LANs?** The PC starts TTL at 128 and **every router takes 1 off**. We crossed one router, so we got 127.
- **Why no routing protocol?** Because **both networks are plugged directly into R1**, so it already knows them. `show ip route` shows them as "C" (connected).
- **What is switch port assignment?** It means **deciding the job of each switch port**: here each port got a **description** (PC0, PC1, Router-R1), was set as an **access port**, and was turned on. It can also mean which VLAN the port is in.
- **What does `switchport mode access` mean?** The port is for **one end device and carries one VLAN**. The other type, trunk, carries many VLANs between switches.
- **Broadcast domains here?** **2, one for each router port**, because routers stop broadcasts.

---

## 4. The idea in plain English

You already know how to make one LAN: PCs on a switch, all in 192.168.1.x. Now picture two labs. Lab 1 uses 192.168.1.0/24 and Lab 2 uses 192.168.2.0/24. PC0 in Lab 1 wants to ping PC2 in Lab 2.

PC0 looks at the destination, sees it is not in its own network, and so hands the packet to its **default gateway**, 192.168.1.1. That gateway is one leg (Gi0/0) of the router. The router has a second leg (Gi0/1), 192.168.2.1, in Lab 2. It looks at its routing table, sees "192.168.2.0 is directly connected on Gi0/1", and sends the packet out of that leg. PC2 replies the same way in reverse.

A router out of the box does nothing: every port is **shut down** and has no IP. So "router configuration" is: give it a name, put an IP on each leg, and turn each leg on with `no shutdown`. A switch works out of the box, so "switch configuration" is about naming it and deciding **what each port is for** (a description, access mode, turned on). That last part is "switch port assignment".

Because the router is in the middle, the reply comes back with **TTL=127** instead of 128: the router took 1 off. And `tracert` shows **2 hops**: the gateway, then PC2.

(The topology drawing is at the start of section 2.)

---

## 5. Theory you need

**Why a router?** A switch connects hosts **within** one network. A router connects **different** networks. Each router port is in a different network and is the default gateway for it.

**Cisco IOS modes (the prompt tells you where you are):**

```
R1>                      user mode: look only (ping, a few show commands)
   | enable
R1#                      privileged mode: all show commands, save, reload
   | configure terminal
R1(config)#              global config: hostname, passwords, banner
   | interface gigabitEthernet 0/0
R1(config-if)#           interface config: ip address, no shutdown, description

exit = go back one level        end (or Ctrl+Z) = jump straight back to #
```

**Running vs startup config.** Everything you type goes into **running-config** (RAM) and is lost on reload. `copy running-config startup-config` (or `write memory`) saves it to NVRAM, which survives power off.

**What "switch port assignment" means.** Deciding, port by port, what each switch port is for:
- **Description** (`description PC0`): a label so you know what is plugged in.
- **Access port** (`switchport mode access`): one VLAN, for an end device like a PC.
- **Trunk port** (`switchport mode trunk`): many VLANs (tagged with 802.1Q), for switch-to-switch links.
- **VLAN membership** (`switchport access vlan 10`): which VLAN the port belongs to. By default every port is in **VLAN 1**.
- **Port security**: which and how many MAC addresses may use a port.

**MAC address table.** A switch learns "this MAC is on this port" from the **source MAC** of every frame it receives. Entries are DYNAMIC and expire after about 5 minutes without traffic.

**VLAN.** A Virtual LAN splits one physical switch into several separate LANs. Ports in different VLANs cannot talk without a router.

---

## 6. Solution (all configs in one place)

### 6.1 IP plan

| Device | Interface | IP | Mask | Gateway | Connects to |
|---|---|---|---|---|---|
| R1 (Router0) | Gi0/0 | 192.168.1.1 | 255.255.255.0 | | Switch0 Gig0/1 |
| R1 (Router0) | Gi0/1 | 192.168.2.1 | 255.255.255.0 | | Switch1 Gig0/1 |
| PC0 | Fa0 | 192.168.1.10 | 255.255.255.0 | 192.168.1.1 | Switch0 Fa0/1 |
| PC1 | Fa0 | 192.168.1.11 | 255.255.255.0 | 192.168.1.1 | Switch0 Fa0/2 |
| PC2 | Fa0 | 192.168.2.10 | 255.255.255.0 | 192.168.2.1 | Switch1 Fa0/1 |
| PC3 | Fa0 | 192.168.2.11 | 255.255.255.0 | 192.168.2.1 | Switch1 Fa0/2 |
| S1 (Switch0), S2 (Switch1) | | no IP needed | | | |

### 6.2 R1 (with comments)

```
enable                                    ! > to #
configure terminal                        ! # to (config)#
hostname R1                               ! rename the router
interface gigabitEthernet 0/0             ! leg towards LAN 1 (Switch0)
ip address 192.168.1.1 255.255.255.0      ! gateway IP of LAN 1
no shutdown                               ! router ports are off by default: turn on
exit
interface gigabitEthernet 0/1             ! leg towards LAN 2 (Switch1)
ip address 192.168.2.1 255.255.255.0      ! gateway IP of LAN 2
no shutdown
exit
end                                       ! back to R1#
show ip interface brief                   ! check both ports are up up
```

### 6.3 S1 (Switch0, with comments)

```
enable
configure terminal
hostname S1                               ! rename the switch
interface fastEthernet 0/1                ! port for PC0
description PC0                           ! label the port
switchport mode access                    ! access port: one end device, one VLAN
no shutdown                               ! make sure the port is on
exit
interface fastEthernet 0/2                ! port for PC1
description PC1
switchport mode access
no shutdown
exit
interface gigabitEthernet 0/1             ! uplink to the router
description Router-R1
switchport mode access
no shutdown
exit
end
show interfaces status                    ! check names and connected status
```

### 6.4 S2 (Switch1)

Same as S1 with `hostname S2` and descriptions **PC2**, **PC3**, **Router-R1**. Full block is in Step 6 above.

---

## 7. Verify

**R1# show ip interface brief**
```
Interface              IP-Address      OK? Method Status                Protocol
GigabitEthernet0/0     192.168.1.1     YES manual up                    up
GigabitEthernet0/1     192.168.2.1     YES manual up                    up
GigabitEthernet0/2     unassigned      YES unset  administratively down down
Vlan1                  unassigned      YES unset  administratively down down
```
`up up` is what you want. `administratively down` = you forgot `no shutdown`. `down down` = cable missing or the other end is off.

**R1# show ip route** (should look like)
```
Gateway of last resort is not set

     192.168.1.0/24 is variably subnetted, 2 subnets, 2 masks
C       192.168.1.0/24 is directly connected, GigabitEthernet0/0
L       192.168.1.1/32 is directly connected, GigabitEthernet0/0
     192.168.2.0/24 is variably subnetted, 2 subnets, 2 masks
C       192.168.2.0/24 is directly connected, GigabitEthernet0/1
L       192.168.2.1/32 is directly connected, GigabitEthernet0/1
```
C = the network on that port, L = the router's own address on it.

**PC0 → Command Prompt** (should look like)
```
C:\>ping 192.168.2.10

Pinging 192.168.2.10 with 32 bytes of data:

Request timed out.
Reply from 192.168.2.10: bytes=32 time<1ms TTL=127
Reply from 192.168.2.10: bytes=32 time<1ms TTL=127
Reply from 192.168.2.10: bytes=32 time<1ms TTL=127
```
**TTL=127** proves one router was crossed. Compare `ping 192.168.1.11` (same LAN): TTL=128. The first timeout is ARP.

```
C:\>tracert 192.168.2.10

Tracing route to 192.168.2.10 over a maximum of 30 hops:

  1   0 ms      0 ms      0 ms      192.168.1.1
  2   0 ms      0 ms      0 ms      192.168.2.10

Trace complete.
```
2 hops: the gateway, then the destination.

**S1> show mac address-table** (from the class screenshot)
```
          Mac Address Table
-------------------------------------------

Vlan    Mac Address       Type        Ports
----    -----------       --------    -----

   1    000a.4108.e501    DYNAMIC     Gig0/1
```
That is R1's Gi0/0 MAC, seen on S1's uplink. S2 shows `000a.4108.e502` on Gig0/1 (R1's Gi0/1). Your MAC numbers will be different. Right after a ping you should also see the PCs on Fa0/1 and Fa0/2.

Other useful checks: `show running-config`, `show interfaces status`, `show version`.

---

## 8. Viva questions

1. **What IPs did you give the router?** **Gi0/0 = 192.168.1.1 and Gi0/1 = 192.168.2.1.** Each one is the default gateway of its LAN.
2. **Why does the router need an IP on each port but the switch doesn't?** Each router port is **the gateway of a different network**. A switch **forwards using MAC addresses**, so it only needs an IP for remote management.
3. **What does `no shutdown` do?** It **switches the port on**. **Router ports are off by default**, so without it the link stays red.
4. **Why did `ip address 192.168.1.2` on Gi0/1 give an "overlaps" error?** Because **Gi0/0 is already in 192.168.1.0**, and **two router ports can't be in the same network**. Gi0/1 needs 192.168.2.1.
5. **Name the CLI modes.** **User mode `>`** (look only), **privileged mode `#`** (after `enable`), **global config `(config)#`** (after `configure terminal`), and **interface config `(config-if)#`** (after `interface ...`).
6. **exit vs end?** **`exit` goes back one level.** **`end` jumps straight back to `#`.**
7. **What does `hostname R1` do?** It **changes the device name shown in the CLI prompt** from Router to R1.
8. **What is a default gateway?** It is **the router's IP that a PC sends packets to when the destination is in another network**. For PC0 it is 192.168.1.1.
9. **Why is TTL 127 for a cross-network ping?** The PC sends with TTL 128 and **each router subtracts 1**. One router in between gives 127.
10. **Why don't we need a routing protocol here?** Because **both networks are directly connected to the same router**, so it already knows them.
11. **What do C and L mean in `show ip route`?** **C = a directly connected network.** **L = the router's own IP** on that port.
12. **What is switch port assignment?** **Deciding the job of each switch port.** Here we gave each port a description, made it an access port, and turned it on.
13. **What does `description PC0` do?** It **adds a label to the port** so anyone can see what is plugged into it. It doesn't change how the port works.
14. **Access port vs trunk port?** An **access port carries one VLAN and goes to a PC**. A **trunk port carries many VLANs**, usually between switches.
15. **What does `show interfaces status` show?** **Each switch port's name (description), status (connected or not), VLAN, duplex and speed.**
16. **What does `show mac address-table` show?** **Which MAC address the switch has learned on which port.**
17. **Why does S1's table show only the router's MAC on Gig0/1?** **MAC entries expire after about 5 minutes** without traffic. The PCs were quiet, so they were removed. Ping again and they come back.
18. **Why isn't PC2's MAC in S1's table?** Because **the router puts its own MAC as the sender** when it forwards a packet into LAN 1.
19. **What cable did you use and why?** **Copper straight-through** everywhere, because **PC to switch and switch to router are different kinds of devices**.
20. **Running-config vs startup-config?** **Running-config is in RAM and is lost on reboot.** Startup-config is saved in NVRAM. `write memory` saves running into startup.
21. **How many broadcast and collision domains?** **2 broadcast domains** (one per router port). **6 collision domains** (each used switch port: 3 on S1, 3 on S2).
22. **What is a VLAN?** A VLAN **splits one switch into several separate LANs**. PCs in different VLANs **can't talk without a router**.
23. **What is the default VLAN?** **VLAN 1.** Every port is in VLAN 1 until you change it.
24. **enable password vs enable secret?** **enable secret is stored hashed**, so it can't be read from the config. If both are set, **secret wins**.
