# Experiment 3: Hamming Code (error detection and correction)

[Java](#2-how-to-perform-the-practical) · [C++](#c-implementation) · [Pseudocode](#pseudocode)

**Contents**
1. Aim
2. How to perform the practical
3. Important points / likely questions for this practical
4. The big picture
5. Theory and the worked example
6. The code
7. Sample output (real runs)
8. Wireshark in detail
9. Viva questions

---

## 1. Aim

Write a program for error detection and correction for 7/8 bits ASCII codes using Hamming Codes. Demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.

---

## 2. How to perform the practical

You need: Java, two **Command Prompt** windows, Wireshark.
The lab PCs are **Windows**, so every step gives the Windows way first. The "On Mac:" lines are only a fallback if the lab PC doesn't work and you use your own laptop.

### Sample inputs

| Run | Sender asks | You type | Receiver should print |
|---|---|---|---|
| 1 (no error) | `Enter a character:` | `A` | |
| | `Enter bit position to flip (1-11, 0 = no error):` | `0` | `Syndrome = 0 -> no error`, `character 'A'` |
| 2 (with error) | `Enter a character:` | `A` | |
| | `Enter bit position to flip ...` | `6` | `Syndrome = 6 -> error at position 6`, corrected `10010000100`, `character 'A'` |
| 3 (optional) | `Enter a character:` | `k` | |
| | `Enter bit position to flip ...` | `11` | `Syndrome = 11`, corrected `11001010100`, `character 'k'` |

Expected codeword for `A`: `10010000100`. With bit 6 flipped it becomes `10010100100`.

### Step 1: Make a folder

Open **Command Prompt** (Start menu, type `cmd`, press Enter):
```
cd %USERPROFILE%\Desktop
mkdir hamming
cd hamming
```

On Mac (Terminal):
```bash
cd ~/Desktop
mkdir hamming
cd hamming
```

### Step 2: Create `Receiver.java`

1. Open **Notepad** or **VS Code**. (On Mac: VS Code, or `nano Receiver.java`.)
2. Type in the Receiver code from section 6.
3. Save it as **`Receiver.java`** in the `hamming` folder, exactly that name. In Notepad, set "Save as type" to **All files**, otherwise it becomes `Receiver.java.txt`. The file name must match `public class Receiver`.

### Step 3: Create `Sender.java`

Same thing: type in the Sender code from section 6 and save it as **`Sender.java`**.

Check with `dir` (Mac: `ls`) that you see `Receiver.java` and `Sender.java` and no `.txt` at the end.

### Step 4: Compile both

```
javac Receiver.java Sender.java
```

- No output means success. You'll now have `Receiver.class` and `Sender.class` in the folder.
- If there are errors, javac tells you the file and line number. It's usually a missing `;` or `}`, or a typo.
- If you get `'javac' is not recognized`, see the table at the end of this section.

### Step 5: Open Wireshark and start capturing (BEFORE running the programs)

1. Open **Wireshark**.
2. Pick the loopback interface. Both programs are on one machine and talk to `127.0.0.1`, which only goes through loopback.
   - **Windows:** double-click **Adapter for loopback traffic capture** (older name: "Npcap Loopback Adapter"). If it's missing, reinstall Wireshark and in the Npcap installer tick **"Support loopback traffic"**.
   - **On Mac:** double-click **Loopback: lo0**
3. In the filter bar at the top, type `tcp.port == 5050` and press **Enter**. Now only our program's packets show up.

### Step 6: Run without error first

Open a **second Command Prompt** window and `cd` into the same folder:
```
cd %USERPROFILE%\Desktop\hamming
```
(On Mac: a second Terminal window, `cd ~/Desktop/hamming`.)

**Window 1:**
```
java Receiver
```
It prints `Waiting for sender on port 5050...` and waits. If a **Windows Defender Firewall** popup appears, click **Allow access**.

**Window 2:**
```
java Sender
```
Type `A` and press Enter, then type `0` (no error) and press Enter.

- **Window 1** shows `Syndrome = 0 -> no error` and `character 'A'`.
- **📸 Screenshot both windows.** (Type `cls` first if a window is cluttered; Mac: `clear`.)

### Step 7: Run again with an error

The Receiver stops after one message, so start it again.

**Window 1:**
```
java Receiver
```

**Window 2:**
```
java Sender
```
Type `A`, then `6` (flip bit 6).

- **Window 2** shows `Sending : 10010100100`, the corrupted codeword.
- **Window 1** shows `Syndrome = 6 -> error at position 6`, the corrected code `10010000100`, and `character 'A'`.
- **📸 Screenshot both windows.** This is the main output of the experiment.

### Step 8: Look at the packets in Wireshark

1. Click the red **Stop** square.
2. You'll see two groups of about 10 packets, one group per run:
   ```
   SYN                 -> sender says "let's connect"
   SYN, ACK            -> receiver says "ok"
   ACK                 -> connected (3-way handshake done)
   PSH, ACK  Len=13    -> ⭐ THE DATA: our codeword
   ACK                 -> receiver's TCP: "got it"
   FIN, ACK ... ACK    -> connection closed
   ```
3. Click the **PSH, ACK** packet of the second run. In the bottom pane (hex + text), the right side shows `..10010100100`.
4. **📸 Screenshot this**, with the packet selected and the codeword visible.
5. Optional, but a nice screenshot: right-click that packet → **Follow → TCP Stream**. A window shows the codeword as plain text.

### Step 9: Explain it to the examiner (what to say)

> "The sender turns 'A' into 7-bit ASCII and adds 4 parity bits at positions 1, 2, 4 and 8, using even parity, so we get an 11-bit codeword. I flipped bit 6 on purpose to act like noise. The receiver redid the parity checks: P2 and P4 failed, so the syndrome is 2 + 4 = 6, which means bit 6 is wrong. It flipped bit 6 back and got 'A'. In Wireshark you can see the handshake, then this one data packet carrying the corrupted codeword, then the connection closing. Nothing was resent, because Hamming fixes the error at the receiver itself."

### If something goes wrong

| Problem | Fix |
|---|---|
| `'javac' is not recognized as an internal or external command` (Windows) | The JDK is not on PATH. Use the full path, e.g. `"C:\Program Files\Java\jdk-17\bin\javac" Receiver.java Sender.java` and `"C:\Program Files\Java\jdk-17\bin\java" Receiver` (look in `C:\Program Files\Java` for the real folder name), or ask the lab assistant. |
| Windows Defender Firewall popup | Click **Allow access**. (Mac popup "accept incoming network connections?": click **Allow**.) |
| `Connection refused` | Receiver isn't running. Start `java Receiver` first. |
| `Address already in use` / `BindException` | An old Receiver is still running. Windows: `netstat -ano \| findstr 5050`, take the PID (last column), then `taskkill /PID <pid> /F`. On Mac: `lsof -i :5050`, then `kill <pid>`. Or change `5050` to `6000` in **both** files, compile again and change the Wireshark filter too. |
| File saved as `Receiver.java.txt` (Notepad) | Save again with "Save as type" = **All files**, or rename: `ren Receiver.java.txt Receiver.java`. |
| `class Receiver is public, should be declared in a file named Receiver.java` | File name and class name must match exactly, including capital letters. |
| `Could not find or load main class` | Run `javac` first, and run from inside the folder. Type `java Sender`, not `java Sender.java`. |
| Wrong letter at the receiver | Positions numbered from the wrong side. It must be `charAt(11 - pos)` and print from 11 down to 1. |
| Wireshark shows nothing | Wrong interface (must be the loopback adapter), or filter typo, or capture started after the programs ran. On Windows the loopback adapter needs Npcap with loopback support. |
| Wireshark "no permission" (Mac) | Install/enable ChmodBPF (it comes with Wireshark), then reopen Wireshark. |

Java version: this code uses only old, basic Java, so it compiles on Java 8 too. Port 5050 works on both Windows and Mac (only 5000 is a problem, on Mac, because of AirPlay).

### Two laptops (only if the examiner asks for real peer-to-peer)

1. On the receiver machine, find its IP: `ipconfig` on Windows (look for **IPv4 Address** under Wi-Fi), `ifconfig en0` on Mac. E.g. `192.168.1.23`.
2. In `Sender.java`, change `"127.0.0.1"` to that IP. Compile again.
3. In Wireshark, capture on **Wi-Fi** (not loopback). The filter is the same.
4. When the Windows Defender Firewall popup asks about Java, click **Allow access** (Mac: **Allow**).

---

## 3. Important points / likely questions for this practical

- **Sender or receiver, who checks?** **Only the receiver checks.** The sender just adds the parity bits and sends.
- **Does the receiver ask for a resend?** **No.** The receiver works out which bit is wrong and **flips it back by itself**. This is called **forward error correction**: the fix happens at the receiving end, with nothing sent back. CRC can't do this, so it needs a resend.
- **Why flip a bit on purpose?** On one laptop **real errors basically never happen**, so the demo would never show a correction. Flipping a bit **acts like noise on the wire**.
- **Parity bits for 7 data bits?** **4 parity bits**, so the codeword is 11 bits. The rule is `2^r >= m + r + 1`: with r = 4, 16 >= 7 + 4 + 1 = 12. For 8 data bits it is still 4 (12 bits total).
- **Where are parity bits?** At **positions 1, 2, 4 and 8**, the powers of 2, counted from the right.
- **What is the syndrome?** It is the **number you get by adding up the parity checks that failed**. 0 means no error; any other value is **the position of the wrong bit**. Example: P2 and P4 fail, so 2 + 4 = 6, bit 6 is wrong.
- **Limit?** It can **correct only a 1-bit error**. If 2 bits are wrong, the syndrome points to the wrong place and the receiver "fixes" the wrong bit.
- **What did Wireshark show?** The **3-way handshake**, then **one data packet (PSH, ACK)** with the corrupted codeword `10010100100` readable inside it, then the connection closing (FIN). The `00 0b` before it is just the length (11) that `writeUTF` adds. **No resend packet**, which proves the receiver fixed it alone.
- **Why TCP, not UDP?** Either would work. TCP **never corrupts data on its own**, so **the only error is the one we add**, and the handshake is nice to show in Wireshark. In real networks Hamming works lower down, at the data link layer.

---

## 4. The big picture

### Who does what?

There are two programs, running in two terminals (or on two laptops).

```
 SENDER                                   RECEIVER
 ------                                   --------
 only ENCODES                             CHECKS and CORRECTS
 (adds parity bits)                       (finds the bad bit and flips it back)

 'A'
  -> 7 data bits 1000001
  -> add 4 parity bits
  -> 10010000100
  -> flip one bit on purpose (fake noise)
  -> 10010100100  ----- network ----->    10010100100
                                          -> redo the parity checks
                                          -> syndrome = 6
                                          -> flip bit 6 back -> 10010000100
                                          -> remove parity bits -> 1000001 -> 'A'
```

**The checking happens only at the receiver.** The sender never checks anything. It just builds the codeword and sends it.

**Does the receiver tell the sender "bit 6 is wrong, send again"? No.** That's the whole point of Hamming code: the receiver can **fix the error by itself**, because the syndrome tells it exactly which bit is wrong. Nothing is sent back and nothing is resent. This is called **forward error correction (FEC)**.

Compare with CRC (experiment 4). CRC can only say "something is wrong", not where. So there the receiver **does** reply NAK and the sender **does** resend.

| | Hamming | CRC |
|---|---|---|
| Finds that there's an error? | Yes | Yes |
| Knows which bit? | Yes (syndrome) | No |
| Fixes it how? | Receiver flips the bit itself | Receiver asks the sender to resend |
| Anything sent back? | No | Yes (ACK/NAK) |

### Why does the sender flip a bit on purpose?

A real network almost never corrupts a bit, and on one laptop it never does. If we waited for real noise, the demo would never show a correction. So the sender **asks you which bit to flip** (or 0 for no error), to act like noise on the wire. This is a simulation, and it's fine to say so in the viva.

### What's inside each program

| Sender.java (client) | Receiver.java (server) |
|---|---|
| 1. Read a character, e.g. `A` → ASCII 65 | 1. Open port 5050 and wait for the sender |
| 2. Put its 7 bits into positions 3, 5, 6, 7, 9, 10, 11 | 2. Receive the 11-bit codeword |
| 3. Calculate P1, P2, P4, P8 (even parity) | 3. Redo the 4 parity checks; each failed one adds 1/2/4/8 to the **syndrome** |
| 4. Print the codeword | 4. Syndrome 0 = no error, else flip the bit at that position |
| 5. Ask which bit to flip (fake noise) | 5. Remove parity bits → turn the 7 bits back into a character |
| 6. Connect to the receiver and send | |

### What is Wireshark for?

Wireshark is like a **CCTV camera on the network**. It records every packet going in or out of your laptop and lets you open each one and look inside.

The programs' output only shows what the programs *say* happened. Wireshark is the **proof** that the codeword really left the sender as a packet, travelled over the network, and arrived at the receiver. In the data packet you can literally read `10010100100`, the codeword **with the error in it**. That proves the receiver got the wrong bits and fixed them on its own, with no resend.

---

## 5. Theory and the worked example

### How many parity bits?

For m data bits, pick the smallest r such that:
```
2^r  >=  m + r + 1
```

| Data bits m | Parity bits r | Total | Check |
|---|---|---|---|
| 4 | 3 | 7 (the classic (7,4) code) | 8 >= 8 |
| 7 (7-bit ASCII) | 4 | 11 | 16 >= 12 |
| 8 (8-bit ASCII / byte) | 4 | 12 | 16 >= 13 |

The `+1` is because the syndrome must also be able to say "no error" (value 0).

### Positions (class convention: numbered from the RIGHT)

```
Position : 11 10  9  8  7  6  5  4  3  2  1
Holds    : d7 d6 d5 P8 d4 d3 d2 P4 d1 P2 P1
```

Parity bits sit at powers of 2 (1, 2, 4, 8); data fills the rest.

### Which positions does each parity bit check?

Your paper method: P1 → check 1, skip 1. P2 → check 2, skip 2. P4 → check 4, skip 4. P8 → check 8, skip 8.

```
P1 checks 1, 3, 5, 7, 9, 11
P2 checks 2, 3, 6, 7, 10, 11
P4 checks 4, 5, 6, 7
P8 checks 8, 9, 10, 11
```

**The same rule in binary:** a parity bit p checks every position whose binary form has p's bit turned on.

```
pos  binary   checked by
 1   0001     P1
 2   0010        P2
 3   0011     P1 P2
 4   0100           P4
 5   0101     P1    P4
 6   0110        P2 P4
 7   0111     P1 P2 P4
 8   1000              P8
 9   1001     P1       P8
10   1010        P2    P8
11   1011     P1 P2    P8
```

This binary view is what the code uses: `(pos & p) != 0` means "position pos is checked by p". It's also why the syndrome works. Position 6 = `0110` is checked only by P2 and P4, so if exactly P2 and P4 fail, the bad bit must be 2 + 4 = 6.

### Worked example: encoding 'A' (even parity)

**Step 1.** `A` = 65 = `1000001`, so d7=1, d6=0, d5=0, d4=0, d3=0, d2=0, d1=1.

**Step 2.** Put the data in the non-parity positions:
```
Position : 11 10  9  8  7  6  5  4  3  2  1
Holds    : d7 d6 d5 P8 d4 d3 d2 P4 d1 P2 P1
Value    :  1  0  0  ?  0  0  0  ?  1  ?  ?
```

**Step 3.** Set each parity bit so its group has an **even** number of 1s:
```
P1: positions 3,5,7,9,11  = 1,0,0,0,1  -> two 1s  (even) -> P1 = 0
P2: positions 3,6,7,10,11 = 1,0,0,0,1  -> two 1s  (even) -> P2 = 0
P4: positions 5,6,7       = 0,0,0      -> zero 1s (even) -> P4 = 0
P8: positions 9,10,11     = 0,0,1      -> one 1   (odd)  -> P8 = 1
```

**Step 4.** Codeword:
```
Position : 11 10  9  8  7  6  5  4  3  2  1
Value    :  1  0  0  1  0  0  0  0  1  0  0     ->  10010000100
```

### Worked example: correcting an error

Noise flips position 6. The receiver gets `10010100100`:
```
Position : 11 10  9  8  7  6  5  4  3  2  1
Value    :  1  0  0  1  0  1  0  0  1  0  0
                          ^ flipped
```

The receiver recounts each group, **including** the parity bit itself. Even = OK (0), odd = failed (1):
```
C1: positions 1,3,5,7,9,11  = 0,1,0,0,0,1 -> 2 -> even -> C1 = 0
C2: positions 2,3,6,7,10,11 = 0,1,1,0,0,1 -> 3 -> odd  -> C2 = 1
C4: positions 4,5,6,7       = 0,0,1,0     -> 1 -> odd  -> C4 = 1
C8: positions 8,9,10,11     = 1,0,0,1     -> 2 -> even -> C8 = 0

Syndrome = C8 C4 C2 C1 = 0 1 1 0 = 6   -> bit 6 is wrong, flip it back
Corrected: 10010000100 -> data bits (11,10,9,7,6,5,3) = 1000001 = 'A'
```
Syndrome 0000 means no error.

### 8-bit variant (12-bit codeword)

For 8 data bits you still need 4 parity bits (16 >= 13). Data goes in positions 3, 5, 6, 7, 9, 10, 11, 12, and P8 now checks 8, 9, 10, 11, 12.

In the code:
- Change `11` to `12` everywhere.
- Make the array `new int[13]`.
- In the receiver, use `charAt(12 - pos)`.

### Limits

- The minimum Hamming distance is 3. So it can **correct 1-bit errors**, or **detect up to 2-bit errors**, but not both at once.
- With 2 errors, the syndrome points to a wrong position and the "correction" makes it worse. Adding one extra overall parity bit gives **SEC-DED** (single error correct, double error detect), which is used in ECC RAM.

---

## Pseudocode

**Sender**

```cpp
int ascii = readChar(), bit = 0;
int h[12] = {};
for (int pos : {3, 5, 6, 7, 9, 10, 11})
    h[pos] = (ascii >> bit++) & 1;
for (int p : {1, 2, 4, 8})
    for (int pos = 1; pos <= 11; ++pos)
        if (pos != p && (pos & p)) h[p] ^= h[pos];
print(joinBits(h, 11, 1));  // positions 11 down to 1
int flip = readInt();       // 0 skips the simulated error
if (1 <= flip && flip <= 11) h[flip] ^= 1;
auto socket = connectTcp(receiverIp, 5050);
sendText(socket, joinBits(h, 11, 1));
```

**Receiver**

```cpp
auto socket = acceptTcp(listenTcp(5050));
auto h = indexBits(readText(socket), 11, 1);  // position 11 comes first
int syndrome = 0, ascii = 0;
for (int p : {1, 2, 4, 8}) {
    int parity = 0;
    for (int pos = 1; pos <= 11; ++pos)
        if (pos & p) parity ^= h[pos];
    if (parity) syndrome |= p;
}
if (1 <= syndrome && syndrome <= 11) h[syndrome] ^= 1;
for (int pos : {11, 10, 9, 7, 6, 5, 3}) ascii = (ascii << 1) | h[pos];
print(char(ascii));
```

## 6. The code

The Receiver is the server, so start it first. The Sender is the client.

**Port note:** use **5050**, not 5000. On a Mac, port 5000 is taken by AirPlay, so `new ServerSocket(5000)` fails with "Address already in use". On Windows lab PCs either works.

### Sender.java

```java
import java.io.*;
import java.net.*;
import java.util.Scanner;

public class Sender {

    static final String RECEIVER_IP = "127.0.0.1";   // other laptop's IP for peer-to-peer
    static final int PORT = 5050;   // not 5000: macOS AirPlay Receiver uses 5000

    public static void main(String[] args) throws Exception {
        Scanner sc = new Scanner(System.in);
        System.out.print("Enter a character: ");
        char ch = sc.next().charAt(0);
        int ascii = ch;

        // h[1..11] holds the codeword. Position 1 is the RIGHTMOST bit.
        int[] h = new int[12];

        // 1) Put the 7 data bits in the non-parity positions (3,5,6,7,9,10,11), LSB first
        for (int pos = 1; pos <= 11; pos++) {
            if (pos == 1 || pos == 2 || pos == 4 || pos == 8) continue;   // parity places
            h[pos] = ascii % 2;
            ascii = ascii / 2;
        }

        // 2) Parity bit p (1,2,4,8) checks every position whose binary has p's bit set. Even parity.
        for (int p = 1; p <= 8; p = p * 2) {
            int count = 0;
            for (int pos = 1; pos <= 11; pos++) {
                if ((pos & p) != 0 && pos != p) count += h[pos];
            }
            h[p] = count % 2;
        }

        String code = "";
        for (int pos = 11; pos >= 1; pos--) code += h[pos];       // print position 11 ... 1
        System.out.println("7-bit ASCII of '" + ch + "' : " + Integer.toBinaryString(ch));
        System.out.println("Hamming code (pos 11..1): " + code);

        // 3) Simulate a channel error
        System.out.print("Enter bit position to flip (1-11, 0 = no error): ");
        int e = sc.nextInt();
        if (e >= 1 && e <= 11) {
            h[e] = 1 - h[e];
            code = "";
            for (int pos = 11; pos >= 1; pos--) code += h[pos];
        }
        System.out.println("Sending : " + code);

        // 4) Send over TCP
        Socket socket = new Socket(RECEIVER_IP, PORT);
        DataOutputStream dout = new DataOutputStream(socket.getOutputStream());
        dout.writeUTF(code);
        dout.flush();
        socket.close();
    }
}
```

### Receiver.java

```java
import java.io.*;
import java.net.*;

public class Receiver {

    static final int PORT = 5050;   // not 5000: macOS AirPlay Receiver uses 5000

    public static void main(String[] args) throws Exception {
        ServerSocket server = new ServerSocket(PORT);
        System.out.println("Waiting for sender on port " + PORT + "...");
        Socket socket = server.accept();
        DataInputStream din = new DataInputStream(socket.getInputStream());

        String code = din.readUTF();
        System.out.println("Received (pos 11..1): " + code);

        // Leftmost char is position 11, rightmost is position 1
        int[] h = new int[12];
        for (int pos = 1; pos <= 11; pos++) h[pos] = code.charAt(11 - pos) - '0';

        // 1) Recheck each parity group. Odd count = that check failed -> add p to syndrome
        int syndrome = 0;
        for (int p = 1; p <= 8; p = p * 2) {
            int count = 0;
            for (int pos = 1; pos <= 11; pos++) {
                if ((pos & p) != 0) count += h[pos];
            }
            if (count % 2 != 0) syndrome += p;
        }

        // 2) Syndrome = position of the wrong bit (0 means no error)
        if (syndrome == 0) {
            System.out.println("Syndrome = 0 -> no error");
        } else {
            System.out.println("Syndrome = " + syndrome + " -> error at position " + syndrome);
            h[syndrome] = 1 - h[syndrome];
            String fixed = "";
            for (int pos = 11; pos >= 1; pos--) fixed += h[pos];
            System.out.println("Corrected code      : " + fixed);
        }

        // 3) Take the data bits back out (position 11 is the MSB)
        int ascii = 0;
        for (int pos = 11; pos >= 1; pos--) {
            if (pos == 1 || pos == 2 || pos == 4 || pos == 8) continue;
            ascii = ascii * 2 + h[pos];
        }
        System.out.println("Data bits = " + Integer.toBinaryString(ascii) + " -> character '" + (char) ascii + "'");

        socket.close();
        server.close();
    }
}
```

### What each block does

**Sender**

1. **Read a character.** `sc.next().charAt(0)` takes the first character typed. `int ascii = ch;` gives its ASCII number (A = 65).
2. **Place the data bits.** Walk positions 1 to 11 and skip 1, 2, 4, 8 (parity places). At every other position, put `ascii % 2` (the lowest bit), then do `ascii = ascii / 2`.
   - This is the normal "decimal to binary" method. It produces bits from right to left, which matches our numbering: d1 lands at position 3 and d7 at position 11.
3. **Compute parity.** `p` goes 1, 2, 4, 8.
   - `(pos & p) != 0` is the skip/check rule (see section 5). For example, `6 & 2 = 2`, so 6 is in P2's group; `6 & 1 = 0`, so it isn't in P1's.
   - Count the 1s in the group, not counting `p` itself. `h[p] = count % 2` makes the total even.
4. **Show the codeword.** Print positions 11 down to 1, so position 1 ends up on the right.
5. **Fake an error.** The user types a position, and `h[e] = 1 - h[e]` flips it (0→1 or 1→0). Then rebuild the string.
6. **Send.** `new Socket(ip, port)` connects to the receiver, and `writeUTF(code)` sends the string.

**Receiver**

1. **Wait.** `new ServerSocket(5050)` opens the port and `accept()` waits for the sender. Then `readUTF()` reads the codeword.
2. **Unpack.** Put the string into `h[1..11]`.
   - The leftmost character (index 0) is position 11, so position `pos` is at index `11 - pos`.
   - `- '0'` turns the character `'1'` into the number 1.
3. **Syndrome.** For each `p`, count the 1s in its group, this time **including** `p` itself. If the count is odd, that check failed, so add `p` to the syndrome. The total is the bad position.
4. **Correct.** If the syndrome isn't 0, flip `h[syndrome]`.
5. **Extract the data.** Walk positions 11 down to 1, skip the parity positions, and do `ascii = ascii * 2 + bit` (binary to decimal). Print `(char) ascii`.

---

## 7. Sample output (real runs)

### No error

Sender:
```
Enter a character: A
7-bit ASCII of 'A' : 1000001
Hamming code (pos 11..1): 10010000100
Enter bit position to flip (1-11, 0 = no error): 0
Sending : 10010000100
```

Receiver:
```
Waiting for sender on port 5050...
Received (pos 11..1): 10010000100
Syndrome = 0 -> no error
Data bits = 1000001 -> character 'A'
```

### Error at position 6

Sender:
```
Enter a character: A
7-bit ASCII of 'A' : 1000001
Hamming code (pos 11..1): 10010000100
Enter bit position to flip (1-11, 0 = no error): 6
Sending : 10010100100
```

Receiver:
```
Waiting for sender on port 5050...
Received (pos 11..1): 10010100100
Syndrome = 6 -> error at position 6
Corrected code      : 10010000100
Data bits = 1000001 -> character 'A'
```

### 'k', error at position 11

Sender:
```
Enter a character: k
7-bit ASCII of 'k' : 1101011
Hamming code (pos 11..1): 11001010100
Enter bit position to flip (1-11, 0 = no error): 11
Sending : 01001010100
```

Receiver:
```
Waiting for sender on port 5050...
Received (pos 11..1): 01001010100
Syndrome = 11 -> error at position 11
Corrected code      : 11001010100
Data bits = 1101011 -> character 'k'
```

---

## 8. Wireshark in detail

### The full packet list (real capture of the error-at-6 run, on lo0)

```
No. Source     Destination  Info
1   127.0.0.1  127.0.0.1    58003 -> 5050 [SYN]              <- handshake 1
2   127.0.0.1  127.0.0.1    5050 -> 58003 [SYN, ACK]         <- handshake 2
3   127.0.0.1  127.0.0.1    58003 -> 5050 [ACK]              <- handshake 3
4   127.0.0.1  127.0.0.1    [TCP Window Update] 5050 -> 58003 [ACK]
5   127.0.0.1  127.0.0.1    58003 -> 5050 [PSH, ACK] Len=13  <- OUR DATA
6   127.0.0.1  127.0.0.1    5050 -> 58003 [ACK] Ack=14       <- receiver ACKs the 13 bytes
7   127.0.0.1  127.0.0.1    58003 -> 5050 [FIN, ACK]         <- sender closes
8   127.0.0.1  127.0.0.1    5050 -> 58003 [ACK]
9   127.0.0.1  127.0.0.1    5050 -> 58003 [FIN, ACK]         <- receiver closes
10  127.0.0.1  127.0.0.1    58003 -> 5050 [ACK]
```

### The data packet (packet 5), bottom pane

The last 13 bytes are our data:
```
00 0b 31 30 30 31 30 31 30 30 31 30 30      ..10010100100
```

### What each part means

- **Packets 1–3: TCP 3-way handshake** (SYN, SYN-ACK, ACK). The connection is set up before any data is sent.
  - 58003 is a random ("ephemeral") port the OS gave the sender. 5050 is our receiver's port.
- **Packet 5: our data.** Flags PSH, ACK, with `Len=13`.
  - `00 0b` is a 2-byte length that `writeUTF` adds in front of the string: 0x0b = 11 characters.
  - Then come 11 bytes of `31` and `30`, the ASCII codes of the characters `'1'` and `'0'`. The text column on the right shows `10010100100`, the codeword **with the error at position 6**.
- **Packet 6: ACK.** `Ack=14` means 1 + 13 bytes were received. This is TCP's own acknowledgement, not something our program sends.
- **Packets 7–10: teardown.** Each side sends FIN and gets an ACK (4-way close).

### Extra points if asked

- We send the bits as text characters, so they're easy to read in Wireshark. A real system would pack the 11 bits into 2 bytes.
- Loopback (lo0) has no Ethernet header, just a 4-byte "Null/Loopback" header. On Wi-Fi (two laptops) you'd also see an Ethernet header with MAC addresses.
- There's no packet going back that asks for a resend. That's visible proof of forward error correction.

---

## 9. Viva questions

1. **What is Hamming code?** It is an **error-correcting code**: we add a few **parity bits at positions 1, 2, 4, 8**, and they let the receiver **find and fix a single wrong bit** on its own.
2. **How many parity bits for m data bits?** The **smallest r where 2^r >= m + r + 1**. For 7 data bits that is **r = 4, 11 bits total**; for 8 data bits it is also 4, 12 bits total.
   ```
   2^r  >=  m + r + 1      (the +1 is for the "no error" case)
   ```
3. **Why are the parity bits at positions 1, 2, 4, 8?** These numbers have **only one 1 in binary** (0001, 0010, 0100, 1000). So each parity bit is in exactly one check group, and **the failed checks add up to the exact bad position**. Example: 6 = 4 + 2, so if only P4 and P2 fail, bit 6 is wrong.
4. **What is the syndrome?** It is the **result of the receiver's 4 checks written as a binary number** (C8 C4 C2 C1). **0 means no error**; anything else is **the position of the wrong bit**.
5. **Where is the error checked: sender or receiver?** **At the receiver.** The sender only adds the parity bits.
6. **Does the receiver ask the sender to resend?** **No.** The syndrome tells the receiver exactly which bit is wrong, so it **flips it back itself**. This is **forward error correction** (fix at the receiver, nothing sent back). CRC can only say "something is wrong", so it needs a resend.
7. **Even vs odd parity?** With **even parity** the parity bit is chosen so the group has an **even number of 1s**; with odd parity, an odd number. **We used even parity.**
8. **What is Hamming distance? What's the minimum distance of this code?** Hamming distance is **how many bit positions two codewords differ in**, e.g. 1010 and 1001 differ in 2 places. For Hamming code the **minimum distance is 3**: any two valid codewords differ in at least 3 bits.
9. **How many errors can it detect / correct?** With minimum distance 3, it can **detect up to 2 errors** or **correct 1 error**.
   ```
   detect  = d_min - 1        = 2
   correct = (d_min - 1) / 2  = 1
   ```
10. **What happens with a 2-bit error?** The syndrome is **not zero but points to the wrong position**, so the receiver flips a third bit and makes it worse. The fix is **SEC-DED**: add **one extra parity bit over the whole codeword**, which lets it correct 1 error and at least detect 2.
11. **Error detection vs error correction?** **Detection only knows that something is wrong** (parity, checksum, CRC), so the data must be resent. **Correction also knows where** (Hamming), so the receiver fixes it and **no resend is needed**.
12. **Where is Hamming code used?** In **ECC memory (RAM)**, satellite and space links, and storage. Basically **wherever resending is slow or impossible**.
13. **Single parity bit vs Hamming?** One parity bit can **tell you an error happened but not where**. Hamming uses **several parity bits so it can point to the exact bit**.
14. **Hamming vs CRC?** **Hamming can fix a single-bit error**, and is cheap for small data. **CRC can only detect**, but it is **very good at catching many bits wrong in a row (burst errors)**, which is why Ethernet frames use CRC.
15. **Which OSI layer does error control belong to?** Mainly the **Data Link Layer** (layer 2). The transport layer also has its own checksum for end-to-end checking.
16. **What is code rate / redundancy?** **Code rate = data bits / total bits = 7/11**, meaning 7 of every 11 bits are real data. **Redundancy = 4/11**, the share of extra parity bits.
17. **Why did you use TCP? What did you see in Wireshark?** TCP gives a **reliable connection that is easy to use in Java**. In Wireshark I saw the **3-way handshake (SYN, SYN-ACK, ACK)**, then **one PSH, ACK data packet with the codeword visible as text**, then **FIN/ACK to close**.
18. **What are the 2 extra bytes `00 0b` in the payload?** That is **the length of the string**, added by `writeUTF`. **0x0b = 11**, because the codeword has 11 characters.
19. **Why capture on loopback and not Wi-Fi?** Data sent to **127.0.0.1 never leaves the computer**, so it never reaches the Wi-Fi card. It only appears on the **loopback adapter**. With two laptops we would capture on Wi-Fi.
20. **What is a burst error?** It is when **two or more bits in a row get corrupted**, e.g. from a spike of noise. Plain Hamming can't fix it; **CRC** detects it, and codes like Reed-Solomon or interleaving are used to fix it.

## C++ implementation

Use [`Receiver.cpp`](Receiver.cpp) and [`Sender.cpp`](Sender.cpp). Keep the shared [Socket.h](../Socket.h) in the parent folder. See [C++ socket basics](../00-socket-basics/README.md#c-implementation) for `bind`, `listen`, `accept` and `connect`.

Open a terminal in this experiment folder. The examples use C++17.

### Compile

**Windows (MinGW-w64 g++)**

```powershell
g++ -std=c++17 Receiver.cpp -o Receiver.exe -lws2_32
g++ -std=c++17 Sender.cpp -o Sender.exe -lws2_32
```

**Linux (g++)**

```bash
g++ -std=c++17 Receiver.cpp -o Receiver.out
g++ -std=c++17 Sender.cpp -o Sender.out
```

### Run

| Program | Windows | Linux |
|---|---|---|
| Terminal 1 (start first) | `.\Receiver.exe` | `./Receiver.out` |
| Terminal 2 | `.\Sender.exe` | `./Sender.out` |

Enter a character (for example, A) and a bit to flip. Try 0 for no error, then 6 to see the receiver report the syndrome and correct the bit.

### Walkthrough

An array of 12 integers uses positions 1 through 11. The sender fills the data positions first, then uses `pos & p` to find the positions covered by each even-parity bit. The receiver adds the values of the failed parity checks to get the syndrome.

### C++ viva questions

**Why does the program use `int h[12]` for an 11-bit codeword?**

Position 0 is unused so that the array index matches the numbered bit position.
