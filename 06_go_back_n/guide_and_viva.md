# Experiment 6: Go-Back-N Sliding Window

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

Write a program to simulate Go back N of Sliding Window Protocol in peer to peer mode and demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.

---

## 2. How to perform the practical

Files needed: `Receiver.java`, `Sender.java` (both in this folder, also printed in section 6). Port: **5002**.
Tools: Java, two **Command Prompt** windows, Wireshark.
The lab PCs are **Windows**, so every step gives the Windows way first. The "On Mac:" lines are only a fallback if the lab PC doesn't work and you use your own laptop.

### Sample inputs

| Program | It asks | You type | Meaning |
|---|---|---|---|
| Receiver | (nothing) | | just start it |
| Sender | `Enter number of frames:` | `6` | frames 0 to 5 |
| Sender | `Enter window size:` | `4` | up to 4 frames in flight |
| Sender | `Which frame should be lost? (-1 for none):` | `2` | frame 2 will be "lost" once |

Expected result: frames 3, 4, 5 are discarded by the receiver, and after the timeout the sender goes back and resends **2, 3, 4, 5**.

Also fine: `6`, `3`, `2` (window 3). Then only 3 and 4 were already sent after frame 2, so it resends **2, 3, 4** and sends 5 for the first time afterwards.

### Step 1: Make a folder

Open **Command Prompt** (Start menu, type `cmd`, press Enter):
```
cd %USERPROFILE%\Desktop
mkdir gbn
cd gbn
```
On Mac (Terminal): `cd ~/Desktop`, then the same `mkdir gbn` and `cd gbn`.

### Step 2: Create the two files

1. Open **Notepad** or **VS Code**. (On Mac: VS Code, or `nano Receiver.java`.)
2. Copy the code of `Receiver.java` and save it as **`Receiver.java`** in the `gbn` folder.
3. Copy the code of `Sender.java` and save it as **`Sender.java`**.

In Notepad, set "Save as type" to **All files**, otherwise you get `Sender.java.txt`. Check with `dir` (Mac: `ls`). The file name must match the class name.

### Step 3: Compile both

```
javac Receiver.java Sender.java
```

No output means success.

### Step 4: Open Wireshark and start capturing (BEFORE running the programs)

1. Open **Wireshark**.
2. Pick the loopback interface (both programs talk to `127.0.0.1`):
   - **Windows:** double-click **Adapter for loopback traffic capture** (older name: "Npcap Loopback Adapter"). If it's missing, reinstall Wireshark and in the Npcap installer tick **"Support loopback traffic"**.
   - **On Mac:** double-click **Loopback: lo0**
3. In the filter bar type `tcp.port == 5002` and press **Enter**.

### Step 5: Start the Receiver

**Window 1:**
```
java Receiver
```
```
Waiting for sender on port 5002...
```
If a **Windows Defender Firewall** popup appears, click **Allow access**.

### Step 6: Start the Sender

Open a **second Command Prompt** window and go to the same folder: `cd %USERPROFILE%\Desktop\gbn` (On Mac: a second Terminal, `cd ~/Desktop/gbn`).

**Window 2:**
```
java Sender
```
Type `6`, `4`, `2`. There is one pause of about 2 seconds (the timeout).

Window 2 (Sender):
```
Sent frame 0
Sent frame 1
Frame 2 LOST
Sent frame 3
Received ACK 0 -> window slides, base = 1
Sent frame 4
Received ACK 1 -> window slides, base = 2
Sent frame 5
TIMEOUT for frame 2 -> go back, resend from frame 2
Sent frame 2
Sent frame 3
Sent frame 4
Sent frame 5
Received ACK 2 -> window slides, base = 3
Received ACK 3 -> window slides, base = 4
Received ACK 4 -> window slides, base = 5
Received ACK 5 -> window slides, base = 6
All frames sent.
```
Window 1 (Receiver):
```
Sender connected.
Received frame 0 -> accepted, sent ACK 0
Received frame 1 -> accepted, sent ACK 1
Received frame 3 -> out of order (expected 2), discarded
Received frame 4 -> out of order (expected 2), discarded
Received frame 5 -> out of order (expected 2), discarded
Received frame 2 -> accepted, sent ACK 2
Received frame 3 -> accepted, sent ACK 3
Received frame 4 -> accepted, sent ACK 4
Received frame 5 -> accepted, sent ACK 5
Transfer complete.
```
**📸 Screenshot both windows.** Point at: the three `discarded` lines and the `go back, resend from frame 2` line. Use `cls` to clear a window before a fresh run (Mac: `clear`).

### Wireshark: what to point at

1. Click the red **Stop** square.
2. Change the filter to `tcp.port == 5002 && tcp.len > 0` so only our messages are left.
3. Optional: **View → Time Display Format → Seconds Since Previous Displayed Packet** makes the timeout gap easy to read.
4. You should see roughly this (the exact mix of frames and ACKs in the first burst can differ a little):
   ```
   SYN / SYN, ACK / ACK                  -> 3-way handshake (visible with the plain filter)
   ..FRAME 0, ..FRAME 1, ..FRAME 3       -> burst, no waiting between frames (FRAME 2 never sent)
   ..ACK 0, ..FRAME 4, ..ACK 1, ..FRAME 5
   ..FRAME 2   ⭐ Time ~2.0              -> after the timeout the sender goes back
   ..FRAME 3, ..FRAME 4, ..FRAME 5      -> ⭐ sent AGAIN (they were discarded)
   ..ACK 2, ..ACK 3, ..ACK 4, ..ACK 5
   ..END
   FIN, ACK ... ACK                      -> connection closed
   ```
5. Click the resent `FRAME 3` packet: the bottom pane shows `..FRAME 3` (`00 07` is the length `writeUTF` adds). **📸 Screenshot** with the ~2 s gap before `FRAME 2` visible.
6. To prove frames were sent twice: filter `tcp.port == 5002 && frame contains "FRAME 3"`. Two packets. **📸 Screenshot.** (Do the same for 4 and 5 if asked.)
7. Nice extra: right-click → **Follow → TCP Stream** to see the whole exchange as text. **📸 Screenshot.**

Say clearly: the `ACK n` here are **our program's messages**, not TCP's own ACK flags. Because the sender writes frames back to back, TCP may merge two of them into one packet (e.g. `..FRAME 4..FRAME 5`). That is normal TCP behaviour, not a bug.

### What to say to the examiner

> "In Go-Back-N the sender can send up to N frames, here 4, without waiting for ACKs. The receiver only accepts the exact frame it is expecting and throws away anything that comes out of order. I lost frame 2, so frames 3, 4 and 5 arrived out of order and the receiver threw them away without ACKing them. The last ACK was ACK 1, which means 'everything up to 1 arrived'. The timer for frame 2, the oldest frame without an ACK, ran out, so the sender went back and resent 2, 3, 4 and 5. In Wireshark you can see the burst of frames, the 2-second gap, and frames 3, 4, 5 appearing twice. Resending good frames is the waste that Selective Repeat fixes."

### If something goes wrong

| Problem | Fix |
|---|---|
| `'javac' is not recognized as an internal or external command` (Windows) | The JDK is not on PATH. Use the full path, e.g. `"C:\Program Files\Java\jdk-17\bin\javac" Receiver.java Sender.java` and `"C:\Program Files\Java\jdk-17\bin\java" Receiver` (check the real folder name in `C:\Program Files\Java`), or ask the lab assistant. |
| Windows Defender Firewall popup | Click **Allow access**. (Mac popup "accept incoming network connections?": click **Allow**.) |
| `Connection refused` | Receiver isn't running. Start `java Receiver` first. |
| `Address already in use` / `BindException` | Old Receiver still running. Windows: `netstat -ano \| findstr 5002`, take the PID (last column), then `taskkill /PID <pid> /F`. On Mac: `lsof -i :5002`, then `kill <pid>`. Or change `5002` in **both** files, compile again, change the Wireshark filter. |
| File saved as `Sender.java.txt` (Notepad) | Save again with "Save as type" = **All files**, or rename: `ren Sender.java.txt Sender.java`. |
| `class Sender is public, should be declared in a file named Sender.java` | File name and class name must match exactly, including capital letters. |
| `Could not find or load main class` | Compile first, run from inside the folder, `java Sender` (not `java Sender.java`). |
| Window never slides | Loop must be `next < base + w`, not `next < w`. |
| Sends frames that don't exist | Missing `next < n` in the send loop. |
| Only frame 2 is resent | In the catch block GBN must set `next = base` (go back), not resend one frame. |
| Frame 2 lost forever (endless timeouts) | `lost = -1` is missing. |
| Wireshark shows nothing | Wrong interface (must be the loopback adapter), filter typo, or capture started after the run. |
| No loopback adapter (Windows) / "no permission" (Mac) | Windows: reinstall Wireshark with Npcap and tick "Support loopback traffic". On Mac: enable ChmodBPF. |

The code uses only basic Java, so it compiles on Java 8 too. Port 5002 is fine on Windows and Mac.

### Two laptops (only if the examiner asks for real peer-to-peer)

1. On the receiver machine find its IP: `ipconfig` on Windows (look for **IPv4 Address** under Wi-Fi), `ifconfig en0` on Mac. E.g. `192.168.1.23`.
2. In `Sender.java`, change `"127.0.0.1"` to that IP. Compile again.
3. In Wireshark capture on **Wi-Fi** (not loopback). Same filter.
4. When the Windows Defender Firewall popup asks about Java, click **Allow access** (Mac: **Allow**).

---

## 3. Important points / likely questions for this practical

- **Sender and receiver window sizes?** The **sender can have N frames out** without an ACK (at most 2^m − 1 if sequence numbers have m bits). The **receiver window is 1**: it only accepts the one frame it is expecting next.
- **Why max 2^m − 1, not 2^m?** Take m = 2, so numbers 0–3. If the window were 4 and **all 4 ACKs got lost**, the sender would resend the old frame 0, but the receiver is now expecting a new frame 0. It **can't tell the old copy from the new frame**, so it would accept a duplicate. With a window of 3 this can't happen.
- **What is a cumulative ACK?** **One ACK confirms everything up to that number.** `ACK 3` means "frames 0, 1, 2 and 3 all arrived", so the sender sets `base = 3 + 1 = 4`.
- **What does the receiver do with out-of-order frames?** It **throws them away and sends no ACK** for them. Example: expecting frame 2 but frame 3 arrives, so frame 3 is discarded.
- **What happens on timeout?** The sender **goes back to the oldest frame without an ACK and resends it and every frame after it** (`next = base`). Example: frame 2 lost, so 2, 3, 4, 5 are all resent.
- **How many timers?** **Just one**, for the **oldest frame still waiting for its ACK** (the base).
- **Disadvantage?** It **wastes bandwidth**: frames 3, 4 and 5 arrived fine, but they are **sent again** just because frame 2 before them was lost.
- **Efficiency?** **Much better than Stop-and-Wait**, because the sender keeps sending N frames instead of 1 before waiting. It can reach 100% if N is big enough.
   ```
                     N           Tp (time for a bit to travel the wire)
   Efficiency = ---------,   a = -------------------------------------
                 1 + 2a          Tt (time to push one frame onto the wire)
   ```
- **Is the loss real?** **No, it's simulated.** TCP never loses data, so the program **just skips sending frame 2**. Wireshark shows **no "TCP Retransmission"**; our resent frames look like normal new packets.
- **What did Wireshark show?** The **handshake**, a **burst of frames sent without waiting**, a **~2 second gap**, **frames 2 to 5 sent again**, our ACKs, then END and FIN.

---

## 4. The idea in plain English

Stop-and-Wait wastes time: after every frame the sender sits idle until the ACK comes back. Go-Back-N fixes that. The sender is allowed to have up to **N** frames "in flight" without waiting. Think of the window as N slots. Every time an ACK comes back, the oldest slot frees up, the window slides one step to the right, and one more new frame can go out.

The receiver in Go-Back-N is deliberately simple and strict. It has a window of size 1: it only accepts the exact frame it is expecting next. If frame 2 is missing and frame 3 turns up, the receiver does not keep frame 3. It throws it away and keeps waiting for frame 2. It does not send ACKs for frames it throws away.

So what does the sender do? It keeps one timer for the oldest unacknowledged frame (the "base"). If no ACK arrives in time, the sender says "something went wrong from the base onward" and **goes back** to the base and resends that frame and every frame after it that it had already sent. That is the "go back N".

Our demo sends 6 frames (0 to 5) with window size 4 and loses frame 2. The story:

1. Window is [0 1 2 3]. Sender fires off 0, 1, 2, 3 back-to-back. Frame 2 gets lost on the way.
2. Receiver gets 0: accepts, ACK 0. Window slides to [1 2 3 4], sender sends 4.
3. Receiver gets 1: accepts, ACK 1. Window slides to [2 3 4 5], sender sends 5.
4. Receiver gets 3, then 4, then 5. It was expecting 2 each time, so it discards all three. No ACKs.
5. Sender hears nothing for 2 seconds. Timer for frame 2 (the base) expires.
6. Sender goes back to 2 and resends 2, 3, 4, 5. Receiver accepts them all in order and ACKs each one.

```
   SENDER  window(base..base+3)            RECEIVER (expects)
     |                                        |
     |--- FRAME 0 --------------------------->|  0 ok, ACK 0  (expect 1)
     |--- FRAME 1 --------------------------->|  1 ok, ACK 1  (expect 2)
     |--- FRAME 2 ---X (lost)                 |
     |--- FRAME 3 --------------------------->|  expected 2: DISCARD
     |<---------------------------- ACK 0 ----|
   [0 done, window 1..4]                      |
     |--- FRAME 4 --------------------------->|  expected 2: DISCARD
     |<---------------------------- ACK 1 ----|
   [1 done, window 2..5]                      |
     |--- FRAME 5 --------------------------->|  expected 2: DISCARD
     |                                        |
   [timer for frame 2 runs out]               |
   GO BACK to 2                               |
     |--- FRAME 2 --------------------------->|  2 ok, ACK 2
     |--- FRAME 3 --------------------------->|  3 ok, ACK 3
     |--- FRAME 4 --------------------------->|  4 ok, ACK 4
     |--- FRAME 5 --------------------------->|  5 ok, ACK 5
     |<----------------- ACK 2, 3, 4, 5 ------|
```

Frames 3, 4 and 5 travelled **twice** even though only frame 2 was lost. That waste is the price Go-Back-N pays for its simple receiver. Selective Repeat (experiment 7) removes it.

**Cumulative ACK.** In Go-Back-N an ACK means "I have everything up to and including this number". So if the sender gets ACK 4, it knows 0 to 4 are all safe, even if the ACKs for 2 and 3 got lost. In the code this is the single line `base = ack + 1`.

## 5. Theory you need

**Window sizes.** With m-bit sequence numbers there are 2^m numbers (0 to 2^m − 1), reused cyclically.

- Stop-and-Wait: send window 1, receive window 1, seq numbers 0/1.
- **Go-Back-N: send window ≤ 2^m − 1, receive window = 1, cumulative ACK.**
- Selective Repeat: send window ≤ 2^(m−1), receive window same, receiver buffers out-of-order, individual ACK and NAK.

**Why ≤ 2^m − 1 for GBN?** Take m = 2 (numbers 0 to 3). If the window were 4, the sender sends 0, 1, 2, 3 and all four ACKs are lost. It times out and resends 0. But the receiver, having taken 0 to 3, now expects 0 (the next cycle). It would accept the old frame 0 as new data. With window 3 (0, 1, 2) the receiver would be expecting 3, so a resent 0 is correctly rejected.

**Note on our code.** To keep output readable we use plain frame numbers 0, 1, 2, 3, ... instead of wrapping them modulo 2^m. A real protocol would send `next % (int)Math.pow(2, m)`. Say this if asked.

**Efficiency.**

```
                         Tt              1
  Efficiency (S&W) = ------------- = ---------          a = Tp / Tt
                      Tt + 2·Tp       1 + 2a

                                   N
  Efficiency (GBN, window N) =  ---------    (capped at 1 = 100%)
                                 1 + 2a
```

Example: Tt = 1 ms, Tp = 10 ms, a = 10. Stop-and-Wait gives 1/21, about 4.8%. GBN with N = 7 gives 7/21, about 33%. With N ≥ 21 the link is fully busy. The window needed to fill the pipe is 1 + 2a, which is the **bandwidth-delay product** expressed in frames.

**Comparison of the three.**

| Feature | Stop-and-Wait | Go-Back-N | Selective Repeat |
|---|---|---|---|
| Sender window | 1 | ≤ 2^m − 1 | ≤ 2^(m−1) |
| Receiver window | 1 | 1 | same as sender |
| Seq numbers needed | 1 bit (0/1) | m bits | m bits |
| Out-of-order frames | n/a | discarded | buffered |
| ACK type | one per frame | cumulative | individual (+ NAK) |
| On loss resend | that 1 frame | lost frame and all after it | only the lost frame |
| Timers | 1 | 1 (oldest frame) | 1 per frame |
| Efficiency | 1/(1+2a) | N/(1+2a) | N/(1+2a) |
| Bandwidth waste on error | low (but idle a lot) | high | lowest |
| Complexity | simplest | medium | highest (buffering, sorting) |

## Pseudocode

**Sender**

```cpp
auto [n, window, dropFrame] = readInputs();
auto socket = connectTcp(receiverIp, 5002, /* receiveTimeoutMs */ 2000);
int base = 0, next = 0;
while (base < n) {
    for (; next < n && next < base + window; ++next)
        if (next == dropFrame) dropFrame = -1;
        else sendFrame(socket, next);
    auto reply = readText(socket);
    if (reply == TIMEOUT) next = base;
    else base = ackNumber(reply) + 1;
}
sendText(socket, "END");
```

**Receiver**

```cpp
auto socket = acceptTcp(listenTcp(5002));
int expected = 0;
while (true) {
    string msg = readText(socket);
    if (msg == "END") break;
    int frame = frameNumber(msg);
    if (frame != expected) continue;
    deliver(frame);
    sendAck(socket, frame);
    ++expected;
}
```

## 6. Solution

### Sender.java

```java
import java.io.*;
import java.net.*;
import java.util.Scanner;

public class Sender {

    static final int PORT = 5002;

    public static void main(String[] args) throws Exception {

        Scanner sc = new Scanner(System.in);
        System.out.print("Enter number of frames: ");
        int n = sc.nextInt();
        System.out.print("Enter window size: ");
        int w = sc.nextInt();
        System.out.print("Which frame should be lost? (-1 for none): ");
        int lost = sc.nextInt();

        Socket s = new Socket("127.0.0.1", PORT);
        DataInputStream din = new DataInputStream(s.getInputStream());
        DataOutputStream dout = new DataOutputStream(s.getOutputStream());
        s.setSoTimeout(2000);              // the timer for the oldest frame

        int base = 0;                      // oldest frame not yet ACKed
        int next = 0;                      // next new frame to send

        while (base < n) {

            // 1. send every frame the window allows
            while (next < base + w && next < n) {
                if (next == lost) {
                    System.out.println("Frame " + next + " LOST");
                    lost = -1;
                } else {
                    dout.writeUTF("FRAME " + next);
                    System.out.println("Sent frame " + next);
                }
                next++;
            }

            // 2. wait for an ACK
            try {
                String[] p = din.readUTF().split(" ");
                int ack = Integer.parseInt(p[1]);
                base = ack + 1;            // cumulative: everything up to ack is done
                System.out.println("Received ACK " + ack + " -> window slides, base = " + base);
            } catch (SocketTimeoutException e) {
                System.out.println("TIMEOUT for frame " + base + " -> go back, resend from frame " + base);
                next = base;               // GO BACK N
            }
        }

        dout.writeUTF("END");
        System.out.println("All frames sent.");
        s.close();
    }
}
```

### Receiver.java

```java
import java.io.*;
import java.net.*;

public class Receiver {

    static final int PORT = 5002;

    public static void main(String[] args) throws Exception {

        ServerSocket ss = new ServerSocket(PORT);
        System.out.println("Waiting for sender on port " + PORT + "...");
        Socket s = ss.accept();
        System.out.println("Sender connected.");
        DataInputStream din = new DataInputStream(s.getInputStream());
        DataOutputStream dout = new DataOutputStream(s.getOutputStream());

        int expected = 0;                  // receiver window size = 1

        while (true) {
            String msg = din.readUTF();    // e.g. "FRAME 3"
            if (msg.equals("END")) break;

            int frame = Integer.parseInt(msg.split(" ")[1]);

            if (frame == expected) {
                System.out.println("Received frame " + frame + " -> accepted, sent ACK " + frame);
                dout.writeUTF("ACK " + frame);
                expected++;
            } else {
                System.out.println("Received frame " + frame + " -> out of order (expected "
                        + expected + "), discarded");
            }
        }

        System.out.println("Transfer complete.");
        s.close();
        ss.close();
    }
}
```

### Walkthrough, block by block

**Inputs.** Number of frames `n`, window size `w`, and which frame to lose. Loss is chosen by you, not random, so the demo is repeatable. Setting `lost = -1` after losing it once means the retransmission gets through.

**Socket setup.** Identical to experiment 5 and to your `ServerTCP`/`ClientTCP`: Receiver is the server on 5002, Sender connects to 127.0.0.1:5002, both use `DataInputStream`/`DataOutputStream` with `writeUTF`/`readUTF`.

**Two pointers: `base` and `next`.** These *are* the sliding window. `base` is the oldest frame still waiting for an ACK (left edge). `next` is the next frame that has never been sent. The window covers `base` to `base + w − 1`. The outer loop runs until `base` reaches `n`, meaning every frame is ACKed.

**Step 1, fill the window.** The inner `while` sends frames as long as `next` is still inside the window and there are frames left. The "lost" frame is simply not written to the socket, but `next` still moves past it, exactly like a real sender that transmitted it and the line dropped it.

**Step 2, wait for an ACK.** `readUTF()` blocks for up to 2 seconds (`setSoTimeout(2000)`). If `ACK k` arrives, we set `base = k + 1`. That one line is the cumulative ACK and the window slide. Then the outer loop goes round, step 1 sees free space in the window and sends the next new frame.

**The timeout = going back.** If 2 seconds pass with no ACK, `SocketTimeoutException` is thrown. Its catch block sets `next = base`. On the next round, step 1 starts sending again from `base`, so the lost frame and every frame after it in the window are re-sent. That single assignment is the "go back N".

We use one socket timeout as the single GBN timer (it times the oldest frame). We chose a real `setSoTimeout` over a fake printed timeout because it is one line, the pause is visible, and it shows as a 2 second gap in Wireshark.

**Receiver.** One variable, `expected`. If the frame number equals `expected`, accept it, send `ACK frame`, and `expected++`. Anything else is out of order: print and discard, send nothing. This is the receive window of size 1.

**Ending.** Sender sends `END`, both close, Wireshark shows the FIN packets.

## 7. How to run

Two Command Prompt windows in this folder (On Mac: two Terminal windows). Receiver first.

```
REM Window 1
javac Receiver.java
java Receiver

REM Window 2
javac Sender.java
java Sender
```

Real output with 6 frames, window 4, frame 2 lost (typed inputs shown after the prompts):

**Sender (Window 2)**

```
Enter number of frames: 6
Enter window size: 4
Which frame should be lost? (-1 for none): 2
Sent frame 0
Sent frame 1
Frame 2 LOST
Sent frame 3
Received ACK 0 -> window slides, base = 1
Sent frame 4
Received ACK 1 -> window slides, base = 2
Sent frame 5
TIMEOUT for frame 2 -> go back, resend from frame 2
Sent frame 2
Sent frame 3
Sent frame 4
Sent frame 5
Received ACK 2 -> window slides, base = 3
Received ACK 3 -> window slides, base = 4
Received ACK 4 -> window slides, base = 5
Received ACK 5 -> window slides, base = 6
All frames sent.
```

**Receiver (Window 1)**

```
Waiting for sender on port 5002...
Sender connected.
Received frame 0 -> accepted, sent ACK 0
Received frame 1 -> accepted, sent ACK 1
Received frame 3 -> out of order (expected 2), discarded
Received frame 4 -> out of order (expected 2), discarded
Received frame 5 -> out of order (expected 2), discarded
Received frame 2 -> accepted, sent ACK 2
Received frame 3 -> accepted, sent ACK 3
Received frame 4 -> accepted, sent ACK 4
Received frame 5 -> accepted, sent ACK 5
Transfer complete.
```

Read it together with the diagram in section 4: three frames (3, 4, 5) are discarded and later sent again.

## 8. Wireshark demo

**Same laptop (localhost).**

1. Open Wireshark, choose **Adapter for loopback traffic capture** on Windows, or **Loopback: lo0** on Mac (traffic to 127.0.0.1 does not go through Wi-Fi). If the Windows loopback adapter is missing, reinstall Wireshark with Npcap and tick "Support loopback traffic". If no interfaces appear on macOS, install ChmodBPF from the Wireshark installer.
2. Start capture. Run Receiver, then Sender. Stop capture after "Transfer complete".
3. Filter: `tcp.port == 5002`. To see only packets carrying our messages: `tcp.port == 5002 && tcp.len > 0`.

**Two laptops (peer to peer).** Same Wi-Fi. On the Receiver machine run `ipconfig` on Windows (the **IPv4 Address** under Wi-Fi) or `ifconfig en0` on Mac (the `inet` address), e.g. 192.168.1.7, and put it in place of `"127.0.0.1"` in `Sender.java`. Capture on **Wi-Fi** (Mac: **Wi-Fi: en0**) with the same filter. Click **Allow access** on the Windows Defender Firewall popup (Mac: Allow on the firewall prompt).

**What to point at.**

- **3-way handshake**: `[SYN]`, `[SYN, ACK]`, `[ACK]` between the Sender's random port and 5002.
- **Frames as TCP segments.** Click a packet with data and look at the bytes pane: `writeUTF` puts a 2 byte length first, so `FRAME 3` is `00 07 46 52 41 4d 45 20 33`, ASCII `..FRAME 3`.
- **The burst.** Several `FRAME` segments leave the Sender one after another without waiting for an ACK in between. That is the window in action (compare with experiment 5 where every frame waits for its ACK).
- **Our ACKs** (`..ACK 0`, `..ACK 1`) going the other way. These are application data, different from TCP's own `[ACK]` flag packets with Len = 0.
- **Go back.** After `FRAME 5` there is a 2 second gap in the Time column (the timeout), then `FRAME 2, 3, 4, 5` appear again. Frames 3, 4, 5 are visible twice in the capture.
- **Follow > TCP Stream** (right-click a packet) shows the whole exchange as text; good screenshot.
- **Teardown**: `[FIN, ACK]` packets at the end.

Note: since the Sender writes several frames back to back, TCP may sometimes pack two of our messages into one segment (Nagle's algorithm), e.g. `..FRAME 4..FRAME 5` in one packet. That is TCP being efficient, not a bug. Adding `s.setTcpNoDelay(true);` after creating the socket makes it send each message separately if you want a cleaner capture.

**The honest point.** Our Go-Back-N runs at the **application layer on top of TCP**. TCP is reliable, so frame 2 was never really lost; the Sender just skipped writing it. Wireshark therefore shows no "TCP Retransmission" warning; the resent frames are ordinary new TCP segments that happen to contain `FRAME 2` again. Real GBN would live at the data link layer or run over an unreliable channel such as UDP. Interestingly, TCP itself uses sliding windows internally, and you can see TCP's own window in each packet's "Window" field.

## 9. Writing it from scratch in the exam

**One base for all three experiments.** Experiments 5, 6 and 7 have identical socket setup; only the loop changes.

```java
// Receiver base (server)
ServerSocket ss = new ServerSocket(PORT);
Socket s = ss.accept();
DataInputStream din = new DataInputStream(s.getInputStream());
DataOutputStream dout = new DataOutputStream(s.getOutputStream());
while (true) {
    String msg = din.readUTF();
    if (msg.equals("END")) break;
    // ... parse frame number, decide, maybe dout.writeUTF("ACK " + x);
}
s.close(); ss.close();

// Sender base (client)
Scanner sc = new Scanner(System.in);   // n, w, lost
Socket s = new Socket("127.0.0.1", PORT);
DataInputStream din = new DataInputStream(s.getInputStream());
DataOutputStream dout = new DataOutputStream(s.getOutputStream());
s.setSoTimeout(2000);
// ... window loop
dout.writeUTF("END");
s.close();
```

**The GBN-specific part to memorise** is just this shape:

```
while (base < n) {
    while (next < base + w && next < n) { lose-or-send(next); next++; }
    try   { read ACK k;  base = k + 1; }
    catch (SocketTimeoutException e) { next = base; }
}
```

and on the receiver: `if (frame == expected) { ACK; expected++; } else discard;`

**Order to write.** Imports and `throws Exception`, Receiver fully (it is short), Sender inputs, socket setup, the two-step loop, `END`, close. Compile both, run Receiver first.

**Common mistakes.**
- Writing `next < w` instead of `next < base + w` (window never slides).
- Forgetting `next < n` (sends frames that do not exist).
- In the catch block writing `base = next` or resending only one frame: GBN must set `next = base`.
- Forgetting `lost = -1`, so frame 2 is lost forever.
- Receiver ACKing discarded frames with their own number (breaks the cumulative meaning).
- Starting Sender before Receiver (`Connection refused`) or reusing a port still held by an old process.

## 10. Viva questions

1. **Why is it called Go-Back-N?** Because on a timeout the sender **goes back to the oldest frame that has no ACK and resends it and all frames after it**. Example: frames 0–5 sent, frame 2 lost, so it goes back and resends 2, 3, 4, 5.
2. **What is the sender and receiver window size in GBN?** The **sender window is up to 2^m − 1** (m = number of bits in the sequence number). The **receiver window is exactly 1**.
3. **Why can't the sender window be 2^m?** Take m = 2, numbers 0–3, window 4. If **all 4 ACKs are lost**, the sender resends old frame 0, but the receiver is **now expecting a new frame 0**. It **can't tell them apart** and would accept a duplicate as new data.
4. **What is a cumulative ACK?** **One ACK confirms all frames up to that number.** `ACK 4` means frames 0 to 4 all arrived. So **if ACK 3 is lost, ACK 4 still covers it**.
5. **What does the receiver do with out-of-order frames?** It **throws them away**, because its window is 1 and it only takes the exact frame it expects. It either sends nothing or repeats the last good ACK; **ours sends nothing**.
6. **How many timers does GBN need?** **One**, for the **oldest frame still waiting for an ACK**. When it runs out, everything from that frame onward is resent.
7. **How did you implement the timer?** With **`socket.setSoTimeout(2000)`**. If no ACK comes in 2 seconds, `readUTF()` throws a **`SocketTimeoutException`**, and the catch block sets **`next = base`** so sending restarts from the oldest unACKed frame.
8. **Disadvantage of GBN?** It **wastes bandwidth** on noisy links: **one lost frame forces many frames that arrived fine to be sent again**.
9. **Advantage over Stop-and-Wait?** **Pipelining**: the sender **keeps up to N frames on the way at once** instead of waiting after every frame, so the link is used much better.
   ```
                       1                       N              Tp (travel time)
   Stop-and-Wait = ---------     GBN = ---------,     a = --------------------
                    1 + 2a                1 + 2a              Tt (send time)
   ```
10. **What window size makes the link 100% utilised?** The window must be **big enough to keep sending for one full round trip**, so the first ACK comes back before the sender runs out of window.
    ```
    N  >=  1 + 2a
    ```
11. **What is the bandwidth-delay product?** It is **how many bits can be "on the wire" at the same time**: bandwidth × round-trip time. The **window should be at least this big** so the sender never sits idle.
12. **What is piggybacking?** When both sides send data, the receiver **puts its ACK inside a data frame it was sending anyway**, instead of a separate ACK frame. This **saves bandwidth**; TCP does this.
13. **Does GBN use NAK?** **Not normally.** It **relies on the timeout** to notice a loss (some versions add a NAK, "frame k missing", to go back earlier). NAK is typical of Selective Repeat.
14. **Where does the window "slide"?** **When an ACK arrives.** The base moves to ack + 1, which **frees space on the right** so new frames can be sent. Example: window 0–3, ACK 1 arrives, window becomes 2–5.
15. **What sequence numbers does your program use?** **Plain frame numbers 0, 1, 2, ...** so the output is easy to read. A real protocol with m-bit numbers would **wrap around**, using `frame % 2^m`.
16. **Which ARQ does TCP use?** **A mix.** It uses a **sliding window with cumulative ACKs like Go-Back-N**, but it **keeps out-of-order data**, and with **SACK** (selective ACK) it resends only the missing parts, like Selective Repeat.
17. **Is the loss real in your Wireshark capture?** **No.** TCP never loses data. Our ARQ is **simulated in the program**, and the "lost" frame was **simply never written** to the socket.
18. **GBN vs Selective Repeat in one line?** **GBN has a simple receiver but resends many frames; SR has a receiver that stores out-of-order frames, so it resends only the lost one.**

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

Try 5 frames, window size 3, and a lost frame 1. The receiver discards out-of-order frames, and the sender starts retransmitting at frame 1 when its two-second wait expires.

### Walkthrough

The sender tracks the oldest unacknowledged frame in `base` and the next new frame in `next`. An ACK moves `base` to `ack + 1`. A receive timeout configured by `setsockopt` with `SO_RCVTIMEO` resets `next` to `base`.

### C++ viva questions

**Which variable does the sender reset to retransmit the window?**

It sets `next` to `base`, the index of the oldest unacknowledged frame.
