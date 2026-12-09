# Experiment 4: CRC (Cyclic Redundancy Check)

[Java](#2-how-to-perform-the-practical) · [C++](#c-implementation) · [Pseudocode](#pseudocode)

**Contents**
1. Aim
2. How to perform the practical
3. Important points / likely questions for this practical
4. The idea in plain English
5. Theory you need
6. Solution
7. How to run
8. Wireshark demo
9. Writing it from scratch in the exam
10. Viva questions

---

## 1. Aim

Write a program for error detection and correction using CRC. Demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.

---

## 2. How to perform the practical

Files needed: `Receiver.java`, `Sender.java` (both in this folder, also printed in section 6). Port: **5050**.
Tools: Java, two **Command Prompt** windows, Wireshark.
The lab PCs are **Windows**, so every step gives the Windows way first. The "On Mac:" lines are only a fallback if the lab PC doesn't work and you use your own laptop.

**Java version:** the code works on Java 8 and newer. Check with `java -version` before you start.

### Sample inputs

| Run | Sender asks | You type | What should happen |
|---|---|---|---|
| 1 (no error) | `Enter data bits:` | `100100` | |
| | `Enter generator (divisor):` | `1101` | CRC remainder `001`, codeword `100100001` |
| | `Enter bit position to flip (1 = leftmost, 0 = no error):` | `0` | Receiver: remainder `000`, sends ACK |
| 2 (with error) | `Enter data bits:` | `100100` | |
| | `Enter generator (divisor):` | `1101` | same codeword `100100001` |
| | `Enter bit position to flip ...` | `3` | sends `101100001`, Receiver: remainder `110`, NAK, sender resends, then ACK |

The Receiver asks nothing. You only type into the Sender.

### Step 1: Make a folder

Open **Command Prompt** (Start menu, type `cmd`, press Enter):
```
cd %USERPROFILE%\Desktop
mkdir crc
cd crc
```
On Mac (Terminal): `cd ~/Desktop`, then the same `mkdir crc` and `cd crc`.

### Step 2: Create the two files

1. Open **Notepad** or **VS Code**. (On Mac: VS Code, or `nano Receiver.java`.)
2. Copy the code of `Receiver.java` and save it as **`Receiver.java`** in the `crc` folder.
3. Copy the code of `Sender.java` and save it as **`Sender.java`**.

In Notepad, set "Save as type" to **All files**, otherwise you get `Sender.java.txt`. Check with `dir` (Mac: `ls`). The file name must match the class name (`public class Receiver`, `public class Sender`).

### Step 3: Compile both

```
javac Receiver.java Sender.java
```

No output means success. You now have `Receiver.class` and `Sender.class`.

### Step 4: Open Wireshark and start capturing (BEFORE running the programs)

1. Open **Wireshark**.
2. Pick the loopback interface (both programs talk to `127.0.0.1`):
   - **Windows:** double-click **Adapter for loopback traffic capture** (older name: "Npcap Loopback Adapter"). If it's missing, reinstall Wireshark and in the Npcap installer tick **"Support loopback traffic"**.
   - **On Mac:** double-click **Loopback: lo0**
3. In the filter bar type `tcp.port == 5050` and press **Enter**.

### Step 5: Run 1, no error

Open a **second Command Prompt** window and go to the same folder: `cd %USERPROFILE%\Desktop\crc` (On Mac: a second Terminal, `cd ~/Desktop/crc`).

**Window 1** (Receiver first, it is the server):
```
java Receiver
```
```
Waiting for sender on port 5050...
```
If a **Windows Defender Firewall** popup appears, click **Allow access**.

**Window 2:**
```
java Sender
```
Type `100100`, `1101`, `0` (see Sample inputs).

Window 2 ends with:
```
Codeword     : 100100001
Sent         : 100100001
Receiver says: ACK
```
Window 1 shows:
```
Received 100100001  remainder = 000
No error. Data = 100100 -> sending ACK
```
**📸 Screenshot both windows.** (Use `cls` to clear a window first if needed; Mac: `clear`.)

### Step 6: Run 2, with an error (the main demo)

The Receiver stops after the ACK, so start it again.

**Window 1:** `java Receiver`
**Window 2:** `java Sender`, then type `100100`, `1101`, `3`.

Window 2 (Sender):
```
Data + zeros : 100100000
CRC remainder: 001
Codeword     : 100100001
Enter bit position to flip (1 = leftmost, 0 = no error): 3
Sent         : 101100001
Receiver says: NAK
Resent       : 100100001
Receiver says: ACK
```
Window 1 (Receiver):
```
Received 101100001  remainder = 110
Error detected -> sending NAK (please resend)
Received 100100001  remainder = 000
No error. Data = 100100 -> sending ACK
```
**📸 Screenshot both windows.** This shows detection (remainder `110`), NAK, and the resend.

### Wireshark: what to point at

1. Click the red **Stop** square.
2. Tip: change the filter to `tcp.port == 5050 && tcp.len > 0` to hide the empty TCP packets and see only our messages.
3. In the second group of packets (Run 2) you will see, in order:
   ```
   SYN / SYN, ACK / ACK          -> 3-way handshake
   PSH, ACK  Len=6               -> generator  "..1101"
   PSH, ACK  Len=11              -> ⭐ codeword WITH error  "..101100001"
   PSH, ACK  Len=5  (from 5050)  -> ⭐ our "..NAK"
   PSH, ACK  Len=11              -> ⭐ resent good codeword  "..100100001"
   PSH, ACK  Len=5  (from 5050)  -> our "..ACK"
   FIN, ACK ... ACK              -> connection closed
   ```
4. Click the first Len=11 packet. In the bottom pane, the right side shows `..101100001`. The first two bytes `00 09` are the length (9 characters) that `writeUTF` adds. **📸 Screenshot.**
5. Click the NAK packet, then the resent Len=11 packet (`..100100001`). **📸 Screenshot** the resend.
6. Nice extra: right-click any of these → **Follow → TCP Stream**. The whole conversation shows as text: `1101`, `101100001`, `NAK`, `100100001`, `ACK`. **📸 Screenshot.**

Say clearly: the `NAK` and `ACK` here are **our program's messages** (text inside the payload), not TCP's own ACK flag. TCP's ACK flag is in the header of almost every packet. Sometimes TCP may merge two small messages into one packet; that is normal.

### What to say to the examiner

> "Sender and receiver agree on the generator 1101. It has 4 bits, so the CRC will be 3 bits, and I add 3 zeros to the data 100100. Then I do mod-2 division, which is long division using XOR instead of subtraction. The remainder 001 is the CRC, so the codeword is 100100001. I flipped bit 3 to act like noise. The receiver divided 101100001 by 1101 and got 110. That is not zero, so it knew there was an error and sent NAK. CRC can't say which bit is wrong, so the fix is a resend: the sender sent the good codeword again, the remainder was 000, and the receiver sent ACK. Wireshark shows the handshake, the bad codeword, our NAK, the resent codeword, our ACK, and the close."

### If something goes wrong

| Problem | Fix |
|---|---|
| `'javac' is not recognized as an internal or external command` (Windows) | The JDK is not on PATH. Use the full path, e.g. `"C:\Program Files\Java\jdk-17\bin\javac" Receiver.java Sender.java` and `"C:\Program Files\Java\jdk-17\bin\java" Receiver` (check the real folder name in `C:\Program Files\Java`), or ask the lab assistant. |
| Windows Defender Firewall popup | Click **Allow access**. (Mac popup "accept incoming network connections?": click **Allow**.) |
| `Connection refused` | Receiver isn't running. Start `java Receiver` first. |
| `Address already in use` / `BindException` | Old Receiver still running. Windows: `netstat -ano \| findstr 5050`, take the PID (last column), then `taskkill /PID <pid> /F`. On Mac: `lsof -i :5050`, then `kill <pid>`. Or change `5050` to `6000` in **both** files, compile again, and change the Wireshark filter. |
| File saved as `Sender.java.txt` (Notepad) | Save again with "Save as type" = **All files**, or rename: `ren Sender.java.txt Sender.java`. |
| `class Sender is public, should be declared in a file named Sender.java` | File name and class name must match exactly, including capital letters. |
| `Could not find or load main class` | Compile first, run from inside the folder, type `java Sender` (not `java Sender.java`). |
| Wrong remainder (not `001`) | Appended `gen.length()` zeros instead of `gen.length() - 1`, or forgot the `if (r[i] == '1')` check. |
| `ArrayIndexOutOfBoundsException` | Loop must be `i <= r.length - gen.length()`. |
| Receiver says no error even with a flip | Receiver must divide the **whole** received codeword, not just the data part. |
| Programs hang | Both sides are waiting to read. The sender must write first, then read the reply. |
| Wireshark shows nothing | Wrong interface (must be the loopback adapter), filter typo, or capture started after the run. |
| No loopback adapter (Windows) / "no permission" (Mac) | Windows: reinstall Wireshark with Npcap and tick "Support loopback traffic". On Mac: enable ChmodBPF (comes with Wireshark). |

Port 5050 is fine on Windows and Mac (only 5000 is a problem, on Mac, because AirPlay uses it).

### Two laptops (only if the examiner asks for real peer-to-peer)

1. On the receiver machine find its IP: `ipconfig` on Windows (look for **IPv4 Address** under Wi-Fi), `ifconfig en0` on Mac. E.g. `192.168.1.23`.
2. In `Sender.java`, set `RECEIVER_IP` to that IP. Compile again.
3. In Wireshark capture on **Wi-Fi** (not loopback). Same filter.
4. When the Windows Defender Firewall popup asks about Java, click **Allow access** (Mac: **Allow**).

---

## 3. Important points / likely questions for this practical

- **Why append 3 zeros?** The generator `1101` has 4 bits, so the **remainder is always 3 bits**. The **3 zeros make space at the end** where that remainder will go.
- **What is mod-2 division?** It is **normal long division, but you use XOR instead of subtraction**. XOR means: same bits give 0, different bits give 1. So there are no carries and no borrows.
- **How does the receiver decide?** It **divides the whole received codeword by the same generator**. Remainder **`000` means no error**; anything else means some bit got changed.
- **Can CRC correct errors?** **No, it only detects.** It can tell "something is wrong" but not which bit, so the receiver sends **NAK** ("not OK, send again") and the sender **resends**. That detect-and-resend method is called **ARQ (Automatic Repeat reQuest)**. Hamming is the one that fixes the bit by itself.
- **Why did the sender flip a bit?** On one laptop **real errors basically never happen**, so we flip a bit to **act like noise on the wire**.
- **Generator as a polynomial?** **`1101` = x^3 + x^2 + 1.** Each 1 is a power of x, counted from the right starting at x^0.
- **Where is CRC used for real?** **Every Ethernet and Wi-Fi frame** ends with a 4-byte CRC-32 called the **FCS (Frame Check Sequence)**. So CRC is a **data link layer** job.
- **Why can't we see Ethernet's CRC in Wireshark?** The **network card checks the CRC and removes it** before Wireshark ever gets the frame. And on loopback there is no Ethernet frame at all.
- **Our ACK/NAK vs TCP ACK?** **Ours are just text ("ACK"/"NAK") inside the data.** TCP's ACK is a **flag in the TCP header** that TCP sets automatically to say "I got your bytes".
- **What did Wireshark show?** The **handshake**, the **corrupted codeword `101100001`**, **our `NAK`**, the **resent `100100001`**, **our `ACK`**, then FIN to close.

---

## 4. The idea in plain English

Think of a shopkeeper sending a box of 100100 sweets. To be sure nothing gets lost, he and the customer agree on a secret number beforehand, say 13. He adds a few extra sweets so the total divides **exactly** by 13. If the customer counts the box and it does not divide by 13, something went wrong on the way.

CRC is the same idea, but with bits and a special kind of division called **mod-2 division**, where subtraction is just XOR (no borrows, no carries).

- Sender and receiver agree on a **generator** (divisor), e.g. `1101`. It has 4 bits, so the CRC will be 3 bits.
- **Sender:** take the data `100100`, add 3 zeros -> `100100000`, divide by `1101`, keep the 3-bit **remainder** `001`. Replace the zeros with it: codeword `100100001`. This codeword now divides exactly by `1101` (remainder 000).
- **Receiver:** divide whatever arrives by `1101`. Remainder `000` -> accept. Anything else -> an error happened.

```
 Sender.java                                               Receiver.java
 -----------                                               -------------
 data 100100, gen 1101
 100100 + 000 -> divide -> rem 001
 codeword 100100001
 (user flips bit 3 to fake noise)
 101100001  ======= TCP port 5050 =====================>  101100001 / 1101 -> rem 110
                                                           not zero -> ERROR
            <====================================== "NAK"
 resend 100100001 ====================================>   100100001 / 1101 -> rem 000
            <====================================== "ACK"  OK, data = 100100
```

**Important honesty point:** CRC only **detects** errors. It cannot tell **which** bit is wrong. So how does the aim say "correction"? In real networks the receiver simply asks for the frame again (or the sender times out and resends). That is **ARQ** (Automatic Repeat reQuest). Our program shows exactly that: the receiver replies NAK and the sender resends the good copy. "Correction by retransmission". If an examiner asks "can CRC correct?", say: "Not in normal use. It detects, and correction is done by retransmission. Hamming code is the one that corrects."

## 5. Theory you need

### Bits as polynomials

A bit string is written as a polynomial: each 1 is a power of x, counting from the right starting at 0.

```
1101   = 1*x^3 + 1*x^2 + 0*x^1 + 1*x^0  = x^3 + x^2 + 1
100100 = x^5 + x^2
```

The **degree** of the generator (highest power) = r = number of CRC bits. For `1101`, r = 3.

### Why append n-1 zeros?

If the generator has n bits, its degree is r = n - 1 and the remainder is always at most r bits. Appending r zeros is the same as multiplying the data by x^r: it **makes room** at the end for the remainder. Then data * x^r + remainder is exactly divisible by the generator (in mod-2, adding the remainder is the same as subtracting it).

### Mod-2 division rules

- XOR: 0^0 = 0, 1^1 = 0, 0^1 = 1, 1^0 = 1. No carries, no borrows.
- At each step look at the leading bit: if 1, XOR with the generator; if 0, XOR with all zeros (i.e. just move on).
- Drop the leading bit (now 0), bring down the next bit, repeat until all bits are used.

### Full worked example: data 100100, generator 1101

```
                1 1 1 1 0 1        <- quotient (we don't need it)
          ___________________
   1101  )  1 0 0 1 0 0 0 0 0      <- 100100 followed by 3 zeros
            1 1 0 1                   leading 1 -> XOR 1101
            -------
              1 0 0 0              <- drop leading 0, bring down next bit
              1 1 0 1
              -------
                1 0 1 0
                1 1 0 1
                -------
                  1 1 1 0
                  1 1 0 1
                  -------
                    0 1 1 0        <- leading bit is 0 -> XOR 0000
                    0 0 0 0
                    -------
                      1 1 0 0
                      1 1 0 1
                      -------
                        0 0 1      <- REMAINDER = CRC
```

Codeword = `100100` + `001` = **`100100001`**.

Receiver check (no error): `100100001 / 1101` gives remainder `000` -> accept.

Receiver check (bit 3 from the left flipped, `101100001`): the program gives remainder `110` -> not zero -> error detected.

### What errors does CRC catch? (generator of degree r)

| Error type | Detected? |
|---|---|
| All single-bit errors | Yes, if the generator has at least 2 terms (x^r and 1) |
| All double-bit errors | Yes, if the generator does not divide x^t + 1 for t up to the frame length |
| All odd numbers of bit errors | Yes, if (x + 1) is a factor of the generator |
| All burst errors of length <= r | Yes |
| Burst of length r + 1 | With probability 1 - (1/2)^(r-1) |
| Longer bursts | With probability 1 - (1/2)^r |

Our toy generator `1101` = x^3 + x^2 + 1 has value 1 at x = 1 (1+1+1 = 1 in mod 2), so (x+1) is **not** a factor; it does not guarantee catching every odd error. Real generators are chosen carefully.

### Standard generators

| Name | Polynomial | Used in |
|---|---|---|
| CRC-8 | x^8 + x^2 + x + 1 | ATM cell header (HEC) |
| CRC-16-CCITT | x^16 + x^12 + x^5 + 1 | HDLC, Bluetooth, X.25 |
| CRC-32 | x^32 + x^26 + x^23 + x^22 + x^16 + x^12 + x^11 + x^10 + x^8 + x^7 + x^5 + x^4 + x^2 + x + 1 (0x04C11DB7) | Ethernet FCS, Wi-Fi, ZIP, PNG |

### Parity vs Checksum vs CRC vs Hamming

| Method | Detects | Corrects? | Typical use |
|---|---|---|---|
| Single parity | Any odd number of bit errors | No | Serial links, simple memory |
| Checksum (16-bit one's complement sum) | Most errors, weaker than CRC | No | IP header, TCP, UDP |
| CRC | All bursts <= r, all single-bit, very strong | No (retransmit) | Ethernet, Wi-Fi, HDLC (Data Link) |
| Hamming | All 1-bit and 2-bit errors | Yes, 1-bit | ECC RAM, FEC |

## Pseudocode

**Sender**

```cpp
auto [data, gen, flip] = readCrcInputs();
int r = gen.size() - 1;
string work = data + zeros(r);
for (int i = 0; i < data.size(); ++i)
    if (work[i] == '1') xorAt(work, i, gen);  // XOR gen into work at i
string code = data + tail(work, r);
string sent = code;
if (1 <= flip && flip <= sent.size()) toggleBit(sent, flip - 1);
auto socket = connectTcp(receiverIp, 5050);
sendText(socket, gen);
sendText(socket, sent);
if (readText(socket) == "NAK") { sendText(socket, code); print(readText(socket)); }
```

**Receiver**

```cpp
auto socket = acceptTcp(listenTcp(5050));
string gen = readText(socket);
int r = gen.size() - 1;
while (true) {
    string code = readText(socket), work = code;
    for (int i = 0; i + gen.size() <= work.size(); ++i)
        if (work[i] == '1') xorAt(work, i, gen);
    if (tail(work, r) != zeros(r)) { sendText(socket, "NAK"); continue; }
    print(code.substr(0, code.size() - r));
    sendText(socket, "ACK");
    break;
}
```

## 6. Solution

Two files. Receiver is the server (start it first). Sender is the client. The `divide()` method is identical in both.

> Port note: we use **5050**, not 5000. On macOS, port 5000 is taken by the AirPlay Receiver, so a server on 5000 fails with "Address already in use".

### Sender.java

```java
import java.io.*;
import java.net.*;
import java.util.Scanner;

public class Sender {

    static final String RECEIVER_IP = "127.0.0.1";   // other laptop's IP for peer-to-peer
    static final int PORT = 5050;                     // not 5000: macOS AirPlay Receiver uses 5000

    // Mod-2 (XOR) long division. Returns the remainder (last gen.length()-1 bits).
    static String divide(String dividend, String gen) {
        char[] r = dividend.toCharArray();
        for (int i = 0; i <= r.length - gen.length(); i++) {
            if (r[i] == '1') {                            // leading bit 1 -> XOR with generator
                for (int j = 0; j < gen.length(); j++) {
                    r[i + j] = (r[i + j] == gen.charAt(j)) ? '0' : '1';
                }
            }                                             // leading bit 0 -> skip (XOR with 000..)
        }
        return new String(r).substring(r.length - (gen.length() - 1));
    }

    public static void main(String[] args) throws Exception {
        Scanner sc = new Scanner(System.in);
        System.out.print("Enter data bits: ");
        String data = sc.next();
        System.out.print("Enter generator (divisor): ");
        String gen = sc.next();

        // 1) Append (n-1) zeros, divide, append remainder
        String padded = data;
        for (int i = 1; i < gen.length(); i++) padded += "0";   // append (n-1) zeros
        String crc = divide(padded, gen);
        String codeword = data + crc;
        System.out.println("Data + zeros : " + padded);
        System.out.println("CRC remainder: " + crc);
        System.out.println("Codeword     : " + codeword);

        // 2) Simulate a channel error
        System.out.print("Enter bit position to flip (1 = leftmost, 0 = no error): ");
        int e = sc.nextInt();
        char[] c = codeword.toCharArray();
        if (e >= 1 && e <= c.length) c[e - 1] = (c[e - 1] == '0') ? '1' : '0';
        String sent = new String(c);

        // 3) Send generator + codeword over TCP, then wait for ACK / NAK
        Socket socket = new Socket(RECEIVER_IP, PORT);
        DataInputStream din = new DataInputStream(socket.getInputStream());
        DataOutputStream dout = new DataOutputStream(socket.getOutputStream());
        dout.writeUTF(gen);
        dout.writeUTF(sent);
        System.out.println("Sent         : " + sent);

        String reply = din.readUTF();
        System.out.println("Receiver says: " + reply);
        if (reply.equals("NAK")) {                        // "correction" = retransmit the good copy
            dout.writeUTF(codeword);
            System.out.println("Resent       : " + codeword);
            System.out.println("Receiver says: " + din.readUTF());
        }
        socket.close();
    }
}
```

### Receiver.java

```java
import java.io.*;
import java.net.*;

public class Receiver {

    static final int PORT = 5050;

    // Same mod-2 division as the sender
    static String divide(String dividend, String gen) {
        char[] r = dividend.toCharArray();
        for (int i = 0; i <= r.length - gen.length(); i++) {
            if (r[i] == '1') {
                for (int j = 0; j < gen.length(); j++) {
                    r[i + j] = (r[i + j] == gen.charAt(j)) ? '0' : '1';
                }
            }
        }
        return new String(r).substring(r.length - (gen.length() - 1));
    }

    public static void main(String[] args) throws Exception {
        ServerSocket server = new ServerSocket(PORT);
        System.out.println("Waiting for sender on port " + PORT + "...");
        Socket socket = server.accept();
        DataInputStream din = new DataInputStream(socket.getInputStream());
        DataOutputStream dout = new DataOutputStream(socket.getOutputStream());

        String gen = din.readUTF();
        while (true) {
            String code = din.readUTF();
            String rem = divide(code, gen);
            System.out.println("Received " + code + "  remainder = " + rem);

            if (rem.contains("1")) {                       // non-zero remainder
                System.out.println("Error detected -> sending NAK (please resend)");
                dout.writeUTF("NAK");
            } else {
                String data = code.substring(0, code.length() - (gen.length() - 1));
                System.out.println("No error. Data = " + data + " -> sending ACK");
                dout.writeUTF("ACK");
                break;
            }
        }
        socket.close();
        server.close();
    }
}
```

### Walkthrough, block by block

**`divide(dividend, gen)` (both files)**

1. Copy the dividend into a `char[]` so we can change bits in place.
2. Outer loop `i` slides the generator from left to right. It stops when the generator would hang off the end (`i <= length - gen.length()`).
3. If the bit at `i` is `'1'`, XOR the generator into `r[i..i+n-1]`. "XOR of two chars" is written as: same -> `'0'`, different -> `'1'`. If the bit is `'0'`, do nothing (that is the "XOR with 0000" step).
4. When the loop ends, everything except the last `n-1` chars is 0. Those last `n-1` chars are the remainder, returned by `substring`.

**Sender**

1. Read data and generator from the keyboard.
2. A small loop appends the n-1 zeros (`padded += "0"`). Divide to get the CRC, then `codeword = data + crc`.
3. Ask for a position to flip (1 = leftmost). Flip that char in a copy (`sent`); keep `codeword` as the good copy.
4. Connect, send the generator and then `sent` with `writeUTF`. (In real life the generator is fixed by the standard, e.g. CRC-32 for Ethernet; we send it just so you don't have to type it twice.)
5. Read the reply. If `NAK`, resend the good `codeword` and print the second reply.

**Receiver**

1. `ServerSocket(5050)`, `accept()`, open input and output streams.
2. Read the generator once. Then loop: read a codeword, divide it.
3. If the remainder contains any `1`, it is an error: send `NAK` and wait for the next copy.
4. If the remainder is all zeros, strip the last n-1 bits to get the data, send `ACK` and stop.

## 7. How to run

Two Command Prompt windows in this folder (On Mac: two Terminal windows).

Window 1:

```
javac Receiver.java Sender.java
java Receiver
```

Window 2:

```
java Sender
```

(Clean up afterwards with `del *.class`; on Mac `rm *.class`.)

### Real output: no error

Sender:

```
Enter data bits: 100100
Enter generator (divisor): 1101
Data + zeros : 100100000
CRC remainder: 001
Codeword     : 100100001
Enter bit position to flip (1 = leftmost, 0 = no error): 0
Sent         : 100100001
Receiver says: ACK
```

Receiver:

```
Waiting for sender on port 5050...
Received 100100001  remainder = 000
No error. Data = 100100 -> sending ACK
```

### Real output: error at bit 3, detected and retransmitted

Sender:

```
Enter data bits: 100100
Enter generator (divisor): 1101
Data + zeros : 100100000
CRC remainder: 001
Codeword     : 100100001
Enter bit position to flip (1 = leftmost, 0 = no error): 3
Sent         : 101100001
Receiver says: NAK
Resent       : 100100001
Receiver says: ACK
```

Receiver:

```
Waiting for sender on port 5050...
Received 101100001  remainder = 110
Error detected -> sending NAK (please resend)
Received 100100001  remainder = 000
No error. Data = 100100 -> sending ACK
```

## 8. Wireshark demo

### Same laptop

1. Open **Wireshark**. Double-click **Adapter for loopback traffic capture** on Windows, or **Loopback: lo0** on Mac (127.0.0.1 traffic only shows up there).
2. Display filter: `tcp.port == 5050`, press Enter.
3. Run `java Receiver`, then `java Sender` with `100100`, `1101`, flip `3`.
4. Stop the capture.

### Two laptops (peer to peer)

1. On the receiver machine find its IP: `ipconfig` on Windows (the **IPv4 Address** under Wi-Fi), or `ifconfig en0` on Mac (the `inet` line). E.g. `192.168.1.23`.
2. In `Sender.java` set `RECEIVER_IP` to that IP. Same Wi-Fi/hotspot for both.
3. In Wireshark choose **Wi-Fi** (Mac: **Wi-Fi: en0**), same filter. Click **Allow access** on the Windows Defender Firewall popup (Mac: **Allow**).

### What you will see (real capture of the error run, on lo0)

```
No. Info
1   58004 -> 5050 [SYN]                     <- 3-way handshake
2   5050 -> 58004 [SYN, ACK]
3   58004 -> 5050 [ACK]
4   [TCP Window Update] 5050 -> 58004 [ACK]
5   58004 -> 5050 [PSH, ACK] Len=6          <- generator "1101"
6   5050 -> 58004 [ACK]
7   58004 -> 5050 [PSH, ACK] Len=11         <- codeword WITH error "101100001"
8   5050 -> 58004 [ACK]
9   5050 -> 58004 [PSH, ACK] Len=5          <- "NAK" from receiver
10  58004 -> 5050 [ACK]
11  58004 -> 5050 [PSH, ACK] Len=11         <- retransmitted good codeword "100100001"
12  5050 -> 58004 [ACK]
13  5050 -> 58004 [PSH, ACK] Len=5          <- "ACK" from receiver
14  58004 -> 5050 [ACK]
15  5050 -> 58004 [FIN, ACK]                <- teardown
16  58004 -> 5050 [ACK]
17  58004 -> 5050 [FIN, ACK]
18  5050 -> 58004 [ACK]
```

Payload bytes (bottom hex pane) of the data packets:

```
pkt 5 : 00 04 31 31 30 31                      ..1101
pkt 7 : 00 09 31 30 31 31 30 30 30 30 31       ..101100001   <- bit 3 flipped
pkt 9 : 00 03 4e 41 4b                         ..NAK
pkt 11: 00 09 31 30 30 31 30 30 30 30 31       ..100100001   <- correct copy
pkt 13: 00 03 41 43 4b                         ..ACK
```

### What to say to the examiner

- **Handshake (1-3):** SYN, SYN-ACK, ACK sets up the TCP connection.
- **Packet 7:** the corrupted codeword travels; you can read `101100001` in the ASCII column. The first 2 bytes (`00 09`) are the length added by `writeUTF` (9 characters). `31` = `'1'`, `30` = `'0'`.
- **Packet 9:** our application-level NAK. The receiver's CRC check found a non-zero remainder.
- **Packet 11:** the retransmission. This is the "correction" part of the aim: CRC detects, retransmission corrects.
- **Packet 13:** our application ACK. Do not confuse it with the TCP `[ACK]` flag on packets 6, 8, 10, 12, 14, which is TCP acknowledging bytes.
- **15-18:** FIN/ACK connection teardown.
- **Where is the real CRC-32 of Ethernet?** Every Ethernet frame ends with a 4-byte **FCS** (Frame Check Sequence) = CRC-32. Wireshark usually does **not** show it, because the network card checks and strips the FCS before handing the frame to the OS. On lo0 there is no Ethernet at all (just a 4-byte loopback header), so there is no FCS there either. You may see "[FCS Status: Unverified]" or no FCS field. Our program does CRC at the application level so we can see it.

## 9. Writing it from scratch in the exam

### Skeleton to memorise

```java
static String divide(String dividend, String gen) {
    char[] r = dividend.toCharArray();
    for (int i = 0; i <= r.length - gen.length(); i++)
        if (r[i] == '1')
            for (int j = 0; j < gen.length(); j++)
                r[i + j] = (r[i + j] == gen.charAt(j)) ? '0' : '1';
    return new String(r).substring(r.length - (gen.length() - 1));
}

// SENDER
String padded = data;
for (int i = 1; i < gen.length(); i++) padded += "0";
String crc = divide(padded, gen);
String codeword = data + crc;
// flip a bit, writeUTF(gen), writeUTF(sent), readUTF reply, if NAK resend codeword

// RECEIVER
String gen = din.readUTF();
while (true) {
    String code = din.readUTF();
    if (divide(code, gen).contains("1")) dout.writeUTF("NAK");
    else { dout.writeUTF("ACK"); break; }
}
```

### Order to write it in

1. `divide()` first and test it in `main` with `100100000` / `1101` -> must print `001`.
2. Socket shells: Receiver (`ServerSocket`, `accept`, in/out streams), Sender (`Socket`, in/out streams).
3. Sender logic (append zeros, divide, codeword, flip, send).
4. Receiver loop (divide, NAK or ACK).
5. Copy `divide()` into the other file.

### Common mistakes

- Appending `gen.length()` zeros instead of `gen.length() - 1`.
- Loop bound `i < r.length` instead of `i <= r.length - gen.length()` (gives `ArrayIndexOutOfBoundsException`).
- Forgetting the `if (r[i] == '1')` check (XORing even when the leading bit is 0) gives a wrong remainder.
- Receiver dividing the data instead of the whole received codeword.
- Using port 5000 on a Mac (AirPlay). Starting the Sender before the Receiver (`Connection refused`).
- Sender and receiver both waiting to read at the same time (deadlock): the sender must write first, then read the reply.

## 10. Viva questions

1. **What is CRC?** CRC is an **error detection method**. The sender **divides the data by an agreed generator using XOR division** and sends the **remainder along with the data**; the receiver divides again and checks that the remainder is zero.
2. **Why append n-1 zeros?** If the generator has n bits, the **remainder has n-1 bits**. The zeros **make room at the end** for that remainder. Example: generator `1101` has 4 bits, so we add 3 zeros.
3. **Write 1101 as a polynomial.** **x^3 + x^2 + 1.** The highest power is 3 (the degree), so the **CRC is 3 bits**.
4. **How does the receiver decide?** It **divides the whole received codeword by the generator**. **Remainder 0 means accept**; any non-zero remainder means there is an error.
5. **Can CRC correct errors?** **No, it only detects.** The fix is a **resend**, done by an **ARQ protocol** (Automatic Repeat reQuest: Stop-and-Wait, Go-Back-N or Selective Repeat). In our program the receiver **sent NAK and the sender resent** the codeword.
6. **What errors does CRC detect?** **All single-bit errors**, and **all burst errors up to the CRC length** (with 3 CRC bits, any group of up to 3 neighbouring bits that got damaged). If the generator has (x+1) as a factor, it also catches **any odd number of wrong bits**. Most longer bursts are caught too.
7. **Can an error go undetected?** **Yes, but very rarely.** It slips through only if the **pattern of flipped bits happens to divide exactly by the generator**, so the remainder still comes out zero.
8. **Why mod-2 / XOR?** XOR has **no carries or borrows**, so the division can be done **very fast in hardware** with just a shift register and a few XOR gates.
9. **Where is CRC used?** **Ethernet and Wi-Fi frames (CRC-32)**, HDLC and PPP links, Bluetooth (CRC-16), and storage formats like disks, ZIP and PNG files.
10. **Why can't you see the Ethernet FCS in Wireshark?** The **network card checks the CRC-32 itself and removes the 4-byte FCS** before the OS (and Wireshark) gets the frame. On loopback there is no Ethernet frame at all.
11. **CRC vs checksum?** A **checksum just adds the data up** (used in IP, TCP, UDP); it's easy in software but misses more errors. **CRC uses polynomial division, so it is much stronger**, and it is done in hardware at the data link layer.
12. **CRC vs Hamming?** **CRC only detects** (and is very good at it, including bursts), so it needs a resend. **Hamming can fix a single-bit error by itself.**
13. **CRC vs parity?** A **single parity bit only catches an odd number of wrong bits**; if 2 bits flip, it misses it. **CRC catches all of those**, plus bursts.
14. **What is a burst error?** It is when **several bits in a row get damaged**, because noise usually lasts longer than one bit. **CRC is designed to catch these.**
15. **Properties of a good generator?** **Its last bit must be 1** (not divisible by x), so it can catch single-bit errors. It should have **(x+1) as a factor** so it catches any odd number of errors. And it should be **long enough** for the frame size, e.g. CRC-32 for Ethernet.
16. **Which layer does CRC belong to?** The **Data Link Layer**; it sits in the **trailer at the end of each frame**. TCP, UDP and IP use simpler checksums instead.
17. **What did you see in Wireshark?** The **3-way handshake**, the **data packet carrying the codeword with the error**, **our NAK**, the **resent codeword**, **our ACK**, and then **FIN/ACK** to close.
18. **Difference between our "ACK" and the TCP ACK flag?** **Our ACK is just 3 letters of data inside the packet**, sent by our program. **TCP's ACK is a flag in the TCP header**, set automatically by TCP to confirm it received bytes.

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

Enter data bits, a generator and a flip position. Try 0 first, then flip one bit to see NAK followed by a retransmission and ACK.

### Walkthrough

Both programs do mod-2 division in a `string`. A leading 1 means XOR with the generator. The last generator-length minus one bits are the remainder, and a nonzero receiver remainder triggers NAK.

### C++ viva questions

**How do you XOR two bits stored as the characters `'0'` and `'1'`?**

Equal characters produce `'0'` and different characters produce `'1'`.
