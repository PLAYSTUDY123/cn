# Experiment 7: Selective Repeat Sliding Window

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

Write a program to simulate Selective Repeat Modes of Sliding Window Protocol in peer to peer mode and demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.

---

## 2. How to perform the practical

Files needed: `Receiver.java`, `Sender.java` (both in this folder, also printed in section 6). Port: **5003**.
Tools: Java, two **Command Prompt** windows, Wireshark.
The lab PCs are **Windows**, so every step gives the Windows way first. The "On Mac:" lines are only a fallback if the lab PC doesn't work and you use your own laptop.

### Sample inputs

| Run | Sender asks | You type | What it shows |
|---|---|---|---|
| 1 (main demo) | `Enter number of frames:` | `6` | |
| | `Enter window size:` | `4` | |
| | `Which frame should be lost? (-1 for none):` | `2` | receiver buffers 3, 4, 5, sends `NAK 2`, sender resends **only** frame 2 |
| 1b (also fine) | same | `6`, `3`, `2` | window 3: receiver buffers 3, 4, sends `NAK 2`, sender resends **only** frame 2 |
| 2 (optional) | same | `6`, `4`, `5` | last frame lost, no NAK possible, timeout after ~2 s, resends **only** frame 5 |

The Receiver asks nothing. Just start it first.

### Step 1: Make a folder

Open **Command Prompt** (Start menu, type `cmd`, press Enter):
```
cd %USERPROFILE%\Desktop
mkdir sr
cd sr
```
On Mac (Terminal): `cd ~/Desktop`, then the same `mkdir sr` and `cd sr`.

### Step 2: Create the two files

1. Open **Notepad** or **VS Code**. (On Mac: VS Code, or `nano Receiver.java`.)
2. Copy the code of `Receiver.java` and save it as **`Receiver.java`** in the `sr` folder.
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
3. In the filter bar type `tcp.port == 5003` and press **Enter**.

### Step 5: Run 1, frame 2 lost (NAK path)

**Window 1:**
```
java Receiver
```
```
Waiting for sender on port 5003...
```
If a **Windows Defender Firewall** popup appears, click **Allow access**.

Open a **second Command Prompt** window and go to the same folder: `cd %USERPROFILE%\Desktop\sr` (On Mac: a second Terminal, `cd ~/Desktop/sr`).

**Window 2:**
```
java Sender
```
Type `6`, `4`, `2`.

Window 2 (Sender):
```
Sent frame 0
Sent frame 1
Frame 2 LOST
Sent frame 3
Received ACK 0
Sent frame 4
Received ACK 1
Sent frame 5
Received ACK 3
Received NAK 2 -> resending ONLY frame 2
Received ACK 4
Received ACK 5
Received ACK 2
All frames sent.
```
Window 1 (Receiver):
```
Sender connected.
Received frame 0, sent ACK 0
  Delivered frame 0
Received frame 1, sent ACK 1
  Delivered frame 1
Received frame 3 out of order -> BUFFERED, sent ACK 3
  Frame 2 missing -> sent NAK 2
Received frame 4 out of order -> BUFFERED, sent ACK 4
Received frame 5 out of order -> BUFFERED, sent ACK 5
Received frame 2, sent ACK 2
  Delivered frame 2
  Delivered frame 3
  Delivered frame 4
  Delivered frame 5
Transfer complete.
```
**📸 Screenshot both windows.** (Use `cls` to clear a window first if needed; Mac: `clear`.) Point at: `BUFFERED`, `sent NAK 2`, `resending ONLY frame 2`, and frames 2 to 5 delivered in order at the end.

### Step 6 (optional): Run 2, last frame lost (timeout path)

Start `java Receiver` again, then `java Sender` with `6`, `4`, `5`. After a ~2 s pause the Sender prints:
```
TIMEOUT for frame 5 -> resending ONLY frame 5
Received ACK 5
All frames sent.
```
Use this if the examiner asks "what if no later frame arrives to trigger the NAK?". **📸 Screenshot.**

### Wireshark: what to point at

1. Click the red **Stop** square.
2. Change the filter to `tcp.port == 5003 && tcp.len > 0` so only our messages are left.
3. For Run 1 you should see roughly this (the exact mix of frames and ACKs can differ a little):
   ```
   SYN / SYN, ACK / ACK                  -> 3-way handshake (visible with the plain filter)
   ..FRAME 0, ..FRAME 1, ..FRAME 3       -> burst (FRAME 2 never sent)
   ..ACK 0, ..FRAME 4, ..ACK 1, ..FRAME 5
   ..ACK 3, ..NAK 2      ⭐ from 5003    -> receiver reports the gap
   ..FRAME 2             ⭐ to 5003      -> only the missing frame is resent, right after the NAK
   ..ACK 4, ..ACK 5, ..ACK 2
   ..END
   FIN, ACK ... ACK                      -> connection closed
   ```
4. Click the `NAK 2` packet: the bottom pane shows `..NAK 2`. Then click the `FRAME 2` packet after it. **📸 Screenshot.**
5. Show that 3, 4, 5 were **not** resent: filter `tcp.port == 5003 && frame contains "FRAME 3"` shows only **one** packet. (In Go-Back-N the same filter shows two.) **📸 Screenshot.**
6. If you did Run 2: there is a ~2 s gap in the Time column before `FRAME 5` appears (use **View → Time Display Format → Seconds Since Previous Displayed Packet**).
7. Nice extra: right-click → **Follow → TCP Stream** to see the whole exchange as text. **📸 Screenshot.**

Say clearly: the `ACK n` and `NAK n` here are **our program's messages**, not TCP's own ACK flags. The receiver writes `ACK 3` and `NAK 2` back to back, so TCP may merge them into one packet (`..ACK 3..NAK 2`). That is normal.

### What to say to the examiner

> "In Selective Repeat both the sender and the receiver have a window, here 4. The receiver does not throw away frames that arrive out of order; it keeps them in a buffer and sends a separate ACK for each one. I lost frame 2. Frames 3, 4 and 5 arrived, were stored and ACKed, and the receiver sent NAK 2, meaning 'frame 2 is missing'. The sender resent only frame 2, not 3, 4, 5 like Go-Back-N would. When frame 2 arrived, the receiver handed over 2, 3, 4, 5 in order. If the last frame is lost, no later frame arrives to show the gap, so there is no NAK; the sender's timer runs out and it resends just that frame. In Wireshark you can see our NAK, a single resend of frame 2, and frames 3, 4, 5 appearing only once."

### If something goes wrong

| Problem | Fix |
|---|---|
| `'javac' is not recognized as an internal or external command` (Windows) | The JDK is not on PATH. Use the full path, e.g. `"C:\Program Files\Java\jdk-17\bin\javac" Receiver.java Sender.java` and `"C:\Program Files\Java\jdk-17\bin\java" Receiver` (check the real folder name in `C:\Program Files\Java`), or ask the lab assistant. |
| Windows Defender Firewall popup | Click **Allow access**. (Mac popup "accept incoming network connections?": click **Allow**.) |
| `Connection refused` | Receiver isn't running. Start `java Receiver` first. |
| `Address already in use` / `BindException` | Old Receiver still running. Windows: `netstat -ano \| findstr 5003`, take the PID (last column), then `taskkill /PID <pid> /F`. On Mac: `lsof -i :5003`, then `kill <pid>`. Or change `5003` in **both** files, compile again, change the Wireshark filter. |
| File saved as `Sender.java.txt` (Notepad) | Save again with "Save as type" = **All files**, or rename: `ren Sender.java.txt Sender.java`. |
| `class Sender is public, should be declared in a file named Sender.java` | File name and class name must match exactly, including capital letters. |
| `Could not find or load main class` | Compile first, run from inside the folder, `java Sender` (not `java Sender.java`). |
| Sender stops sending new frames | Missing slide loop `while (base < n && acked[base]) base++;`. |
| `ArrayIndexOutOfBoundsException` at the end | The slide loop needs `base < n` before `acked[base]`. |
| Sender resends 3, 4, 5 too | You wrote GBN logic (`base = k + 1` or `next = base`). SR ACKs are individual: `acked[k] = true`. |
| Receiver prints "Delivered 3" before 2 | Deliver only with `while (buffer[expected])`. |
| Frame lost forever (endless timeouts) | `lost = -1` is missing. |
| Wireshark shows nothing | Wrong interface (must be the loopback adapter), filter typo, or capture started after the run. |
| No loopback adapter (Windows) / "no permission" (Mac) | Windows: reinstall Wireshark with Npcap and tick "Support loopback traffic". On Mac: enable ChmodBPF. |

The code uses only basic Java, so it compiles on Java 8 too. Port 5003 is fine on Windows and Mac.

### Two laptops (only if the examiner asks for real peer-to-peer)

1. On the receiver machine find its IP: `ipconfig` on Windows (look for **IPv4 Address** under Wi-Fi), `ifconfig en0` on Mac. E.g. `192.168.1.23`.
2. In `Sender.java`, change `"127.0.0.1"` to that IP. Compile again.
3. In Wireshark capture on **Wi-Fi** (not loopback). Same filter.
4. When the Windows Defender Firewall popup asks about Java, click **Allow access** (Mac: **Allow**).

---

## 3. Important points / likely questions for this practical

- **Window sizes?** The **sender and receiver windows are the same size**, and that size is **at most half of all sequence numbers**: 2^(m−1) if numbers have m bits. Example: m = 2 gives numbers 0–3, so the window is at most 2.
- **Why at most half?** So that **the receiver's new window never uses the same numbers as the old one**. If they overlapped and all ACKs were lost, a **resent old frame would be accepted as a new frame**, which is wrong data.
- **What does the receiver do with out-of-order frames?** It **stores them in a buffer and ACKs each one**, but it **hands them to the upper layer only in the right order**. Example: frames 3, 4, 5 are kept until frame 2 arrives, then 2, 3, 4, 5 are delivered together.
- **What is a NAK?** A **negative ACK**: the receiver says **"frame k is missing, send it now"**. The sender resends immediately **instead of waiting for its timer**.
- **When is the timer needed then?** When **no NAK can be sent**: if the **last frame is lost**, no later frame arrives to show the gap. Also if the NAK itself gets lost.
- **Individual vs cumulative ACK?** In SR, **`ACK k` confirms only frame k**. In Go-Back-N, `ACK k` means **"everything up to k arrived"**.
- **SR vs GBN?** SR **resends only the lost frame**, so less bandwidth is wasted. The cost is that the **receiver needs a buffer** and more complex logic to put frames back in order.
- **Is the loss real?** **No, it's simulated.** TCP never loses data, so the program **just skips sending frame 2**. Wireshark shows **no "TCP Retransmission"**.
- **Real-world SR?** **TCP's SACK option** (selective acknowledgement) works like Selective Repeat: the receiver reports exactly which pieces it has, and only the missing ones are resent.
- **What did Wireshark show?** The **handshake**, a **burst of frames**, **our `NAK 2`**, **one resend of frame 2**, **frames 3 to 5 appearing only once**, then END and FIN.

---

## 4. The idea in plain English

Go-Back-N has a lazy receiver: if frame 2 is missing it throws away 3, 4 and 5 even though they arrived perfectly, and the sender has to send them all again. On a noisy link that wastes a lot of bandwidth.

Selective Repeat makes the receiver smarter. When frame 3 arrives before frame 2, the receiver says "fine, I'll keep you in my buffer for now" and sends **ACK 3** for it. It also notices a gap and tells the sender straight away: **NAK 2**, meaning "frame 2 is missing, please send just that one". The sender resends only frame 2. When frame 2 arrives, the receiver can finally hand frames 2, 3, 4, 5 to the upper layer **in order**, all at once.

So three things are new compared to GBN: the receiver has a buffer (its window is bigger than 1), every frame gets its own individual ACK (not cumulative), and the receiver can send a NAK. If a NAK cannot help (for example the very last frame is lost, so no later frame arrives to reveal the gap), the sender's timer for that frame expires and it resends **only that frame**.

Our demo: 6 frames, window 4, frame 2 lost.

1. Window [0 1 2 3]. Sender sends 0, 1, 2, 3. Frame 2 is lost.
2. Receiver: 0 arrives, ACK 0, deliver 0. 1 arrives, ACK 1, deliver 1.
3. Receiver: 3 arrives but 2 is expected. Buffer 3, send ACK 3, and send NAK 2.
4. Sender: ACK 0 slides the window, send 4. ACK 1 slides it again, send 5.
5. Receiver: 4 and 5 arrive, both buffered and individually ACKed.
6. Sender reads ACK 3 (marks 3 done, but window cannot slide past 2 yet), then NAK 2, and resends **only** frame 2.
7. Receiver: 2 arrives. Now 2, 3, 4, 5 are all present, so it delivers all four in order.
8. Sender gets ACK 4, ACK 5, ACK 2. Everything is ACKed, window slides to the end.

```
   SENDER                                    RECEIVER  [buffer]
     |                                           |
     |--- FRAME 0 ------------------------------>|  ACK 0, deliver 0
     |--- FRAME 1 ------------------------------>|  ACK 1, deliver 1
     |--- FRAME 2 ---X (lost)                    |
     |--- FRAME 3 ------------------------------>|  out of order: buffer [3]
     |<------------------------------- ACK 3 ----|
     |<------------------------------- NAK 2 ----|  "2 is missing"
     |<-- ACK 0 (window 1..4) -------------------|
     |--- FRAME 4 ------------------------------>|  buffer [3 4], ACK 4
     |<-- ACK 1 (window 2..5) -------------------|
     |--- FRAME 5 ------------------------------>|  buffer [3 4 5], ACK 5
   [reads ACK 3, then NAK 2]                     |
     |--- FRAME 2 (ONLY this one) -------------->|  gap filled:
     |                                           |  deliver 2, 3, 4, 5
     |<------------------------------- ACK 2 ----|
   [all ACKed, done]                             |
```

(The arrows for ACK 0/1 are drawn where the sender *reads* them. The receiver actually sent them right after frames 0 and 1.)

Compare with Go-Back-N: there, frames 3, 4, 5 crossed the link twice. Here only frame 2 is sent twice.

## 5. Theory you need

**Window sizes.** m-bit sequence numbers give 2^m numbers, reused cyclically.

- Stop-and-Wait: send window 1, receive window 1, seq numbers 0/1.
- Go-Back-N: send window ≤ 2^m − 1, receive window 1, cumulative ACK.
- **Selective Repeat: send window ≤ 2^(m−1), receive window = send window, receiver buffers out-of-order frames, individual ACK, NAK for missing frames.**

**Why ≤ 2^(m−1) for SR?** Take m = 2 (numbers 0 to 3) and suppose window = 3. Sender sends 0, 1, 2. The receiver gets all three, ACKs them, and its window moves to {3, 0, 1}. All three ACKs are lost. The sender times out and resends old frame 0. The receiver's window contains 0, so it accepts the old frame as if it were the new frame 0. Wrong data. With window = 2 (half of 4), the receiver window after taking 0, 1 is {2, 3}; an old 0 is outside it and is correctly rejected. Rule: the sender and receiver windows together must not exceed the sequence space, so each is at most half.

**Note on our code.** Frame numbers are plain 0, 1, 2, ... (not wrapped modulo 2^m) to keep the output readable, and the receiver's buffer is a simple `boolean[100]`. A real implementation would use `k % 2^m` and accept only frames inside its window.

**Timers.** Ideally one timer per outstanding frame, and only the frame whose timer expires is resent. We use one socket timeout; when it fires we resend only the frames in the window that are still not ACKed, which with one loss is exactly the lost frame. Same visible behaviour, far less code.

**Efficiency.**

```
                         Tt              1
  Efficiency (S&W) = ------------- = ---------          a = Tp / Tt
                      Tt + 2·Tp       1 + 2a

                                       N
  Efficiency (GBN / SR, window N) = ---------    (capped at 1 = 100%)
                                     1 + 2a
```

Without errors GBN and SR have the same efficiency. With errors SR is better because it does not resend frames that already arrived. Window needed to fill the pipe: N ≥ 1 + 2a (the bandwidth-delay product in frames).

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
auto socket = connectTcp(receiverIp, 5003, /* receiveTimeoutMs */ 2000);
vector<bool> acked(n, false);
for (int base = 0, next = 0; base < n;) {
    for (; next < n && next < base + window; ++next)
        if (next == dropFrame) dropFrame = -1; else sendFrame(socket, next);
    if (auto [kind, k] = readReply(socket); kind == ACK) acked[k] = true;
    else if (kind == NAK) sendFrame(socket, k);
    else for (int i : range(base, next)) if (!acked[i]) sendFrame(socket, i);
    while (base < n && acked[base]) ++base;
}
sendText(socket, "END");
```

**Receiver**

```cpp
auto socket = acceptTcp(listenTcp(5003));
int expected = 0;
bool nakSent = false;
set<int> buffered;
for (string msg = readText(socket); msg != "END"; msg = readText(socket)) {
    int k = frameNumber(msg);
    buffered.insert(k); sendAck(socket, k);
    if (k == expected) {
        while (buffered.contains(expected)) deliver(expected++);
        nakSent = false;
    } else if (!nakSent) { sendNak(socket, expected); nakSent = true; }
}
```

## 6. Solution

### Sender.java

```java
import java.io.*;
import java.net.*;
import java.util.Scanner;

public class Sender {

    static final int PORT = 5003;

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
        s.setSoTimeout(2000);              // the timer

        boolean[] acked = new boolean[n];  // which frames are ACKed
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

            // 2. wait for an ACK or NAK
            try {
                String[] p = din.readUTF().split(" ");
                int k = Integer.parseInt(p[1]);
                if (p[0].equals("ACK")) {
                    acked[k] = true;
                    System.out.println("Received ACK " + k);
                } else {
                    System.out.println("Received NAK " + k + " -> resending ONLY frame " + k);
                    dout.writeUTF("FRAME " + k);
                }
            } catch (SocketTimeoutException e) {
                for (int i = base; i < next; i++) {
                    if (!acked[i]) {
                        System.out.println("TIMEOUT for frame " + i + " -> resending ONLY frame " + i);
                        dout.writeUTF("FRAME " + i);
                    }
                }
            }

            // 3. slide window past every ACKed frame
            while (base < n && acked[base]) base++;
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

    static final int PORT = 5003;

    public static void main(String[] args) throws Exception {

        ServerSocket ss = new ServerSocket(PORT);
        System.out.println("Waiting for sender on port " + PORT + "...");
        Socket s = ss.accept();
        System.out.println("Sender connected.");
        DataInputStream din = new DataInputStream(s.getInputStream());
        DataOutputStream dout = new DataOutputStream(s.getOutputStream());

        boolean[] buffer = new boolean[100];   // buffer[k] = frame k is here (max 100 frames)
        int expected = 0;                      // next frame to deliver in order
        boolean nakSent = false;

        while (true) {
            String msg = din.readUTF();        // e.g. "FRAME 3"
            if (msg.equals("END")) break;

            int k = Integer.parseInt(msg.split(" ")[1]);
            buffer[k] = true;
            dout.writeUTF("ACK " + k);         // individual ACK

            if (k == expected) {
                System.out.println("Received frame " + k + ", sent ACK " + k);
                while (buffer[expected]) {     // deliver this + any buffered ones
                    System.out.println("  Delivered frame " + expected);
                    expected++;
                }
                nakSent = false;
            } else {
                System.out.println("Received frame " + k + " out of order -> BUFFERED, sent ACK " + k);
                if (!nakSent) {
                    dout.writeUTF("NAK " + expected);
                    System.out.println("  Frame " + expected + " missing -> sent NAK " + expected);
                    nakSent = true;
                }
            }
        }

        System.out.println("Transfer complete.");
        s.close();
        ss.close();
    }
}
```

### Walkthrough, block by block

**Inputs and socket setup.** Exactly the same as Go-Back-N (experiment 6) except the port is 5003. `n` frames, window `w`, which frame to lose. Loss is chosen by you, so the run is repeatable.

**`acked[]` on the Sender.** Unlike GBN, ACKs are individual, so the sender must remember each frame separately. `acked[k] = true` when `ACK k` arrives.

**Step 1, fill the window.** Same as GBN: send while `next` is inside `base .. base + w − 1`. The lost frame is skipped (never written) but `next` still moves on.

**Step 2, read one message.** It is either `ACK k` or `NAK k`. We split on the space: `p[0]` is the type, `p[1]` the number. ACK marks that frame done. NAK resends exactly frame `k`, nothing else.

**The timeout.** If 2 seconds pass with no message (`SocketTimeoutException`), the sender walks through its window and resends only frames that are still not ACKed. With one lost frame that is exactly the lost frame. This is the safety net for when NAK cannot help, e.g. when the last frame is lost (see the second run below). We used a real `setSoTimeout` because it is one line and the pause shows up in the output and in Wireshark.

**Step 3, slide.** `while (acked[base]) base++` moves the left edge past every frame that is ACKed. If frame 2 is missing, the window is stuck at 2 even though 3, 4, 5 are ACKed; as soon as ACK 2 arrives it jumps straight to 6.

**Receiver: buffer + individual ACK.** Every frame that arrives is stored (`buffer[k] = true`) and ACKed with its own number, whether it is in order or not.

**Receiver: in-order delivery.** If `k == expected`, the `while (buffer[expected])` loop delivers that frame and then any buffered frames right after it. That is how 2, 3, 4, 5 are delivered together once 2 arrives.

**Receiver: NAK.** If `k` is ahead of `expected`, there is a gap, so send `NAK expected` once (`nakSent` stops us sending NAK 2 again for frames 4 and 5). It is reset after the gap is filled so a later gap can get its own NAK.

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

### Run 1: 6 frames, window 4, frame 2 lost (NAK path)

**Sender (Window 2)**

```
Enter number of frames: 6
Enter window size: 4
Which frame should be lost? (-1 for none): 2
Sent frame 0
Sent frame 1
Frame 2 LOST
Sent frame 3
Received ACK 0
Sent frame 4
Received ACK 1
Sent frame 5
Received ACK 3
Received NAK 2 -> resending ONLY frame 2
Received ACK 4
Received ACK 5
Received ACK 2
All frames sent.
```

**Receiver (Window 1)**

```
Waiting for sender on port 5003...
Sender connected.
Received frame 0, sent ACK 0
  Delivered frame 0
Received frame 1, sent ACK 1
  Delivered frame 1
Received frame 3 out of order -> BUFFERED, sent ACK 3
  Frame 2 missing -> sent NAK 2
Received frame 4 out of order -> BUFFERED, sent ACK 4
Received frame 5 out of order -> BUFFERED, sent ACK 5
Received frame 2, sent ACK 2
  Delivered frame 2
  Delivered frame 3
  Delivered frame 4
  Delivered frame 5
Transfer complete.
```

### Run 2: 6 frames, window 4, frame 5 lost (timeout path)

The last frame is lost, so no later frame arrives to reveal the gap and no NAK is sent. The sender's timer fires and it resends only frame 5.

**Sender**

```
Enter number of frames: 6
Enter window size: 4
Which frame should be lost? (-1 for none): 5
Sent frame 0
Sent frame 1
Sent frame 2
Sent frame 3
Received ACK 0
Sent frame 4
Received ACK 1
Frame 5 LOST
Received ACK 2
Received ACK 3
Received ACK 4
TIMEOUT for frame 5 -> resending ONLY frame 5
Received ACK 5
All frames sent.
```

**Receiver**

```
Waiting for sender on port 5003...
Sender connected.
Received frame 0, sent ACK 0
  Delivered frame 0
Received frame 1, sent ACK 1
  Delivered frame 1
Received frame 2, sent ACK 2
  Delivered frame 2
Received frame 3, sent ACK 3
  Delivered frame 3
Received frame 4, sent ACK 4
  Delivered frame 4
Received frame 5, sent ACK 5
  Delivered frame 5
Transfer complete.
```

Use Run 1 for the main demo (it shows buffering and NAK). Mention Run 2 if asked "what if there is no later frame to trigger the NAK?".

## 8. Wireshark demo

**Same laptop (localhost).**

1. Open Wireshark, choose **Adapter for loopback traffic capture** on Windows, or **Loopback: lo0** on Mac (127.0.0.1 traffic never goes through Wi-Fi). If the Windows loopback adapter is missing, reinstall Wireshark with Npcap and tick "Support loopback traffic". If no interfaces appear on macOS, install ChmodBPF from the Wireshark installer.
2. Start capture. Run Receiver, then Sender. Stop after "Transfer complete".
3. Filter: `tcp.port == 5003`. Only packets with our messages: `tcp.port == 5003 && tcp.len > 0`.

**Two laptops (peer to peer).** Same Wi-Fi. On the Receiver machine run `ipconfig` on Windows (the **IPv4 Address** under Wi-Fi) or `ifconfig en0` on Mac (the `inet` address), e.g. 192.168.1.7, and put it in place of `"127.0.0.1"` in `Sender.java`. Capture on **Wi-Fi** (Mac: **Wi-Fi: en0**), same filter. Click **Allow access** on the Windows Defender Firewall popup (Mac: Allow on the firewall prompt).

**What to point at.**

- **3-way handshake**: `[SYN]`, `[SYN, ACK]`, `[ACK]` to port 5003.
- **Frames as TCP segments.** In the bytes pane, `writeUTF` shows a 2 byte length then the text: `FRAME 3` is `00 07 46 52 41 4d 45 20 33`, ASCII `..FRAME 3`.
- **Our ACKs and the NAK.** Segments from 5003 back to the Sender carry `..ACK 3` and `..NAK 2`. These are our application messages, not TCP's own `[ACK]` flag packets (Len = 0).
- **Only one retransmission.** Search the capture: `FRAME 2` appears once (the resend; the "lost" original was never written), while `FRAME 3`, `FRAME 4`, `FRAME 5` appear **only once each**. Put this next to the GBN capture where 3, 4, 5 appear twice; that contrast is the whole experiment. A handy filter: `tcp.port == 5003 && frame contains "FRAME 2"`.
- In Run 2 (last frame lost) you can see a ~2 second gap in the Time column before `FRAME 5` appears: that is the timeout.
- **Follow > TCP Stream** to show the whole conversation as text.
- **Teardown**: `[FIN, ACK]` at the end.

Note: the Receiver writes `ACK 3` and `NAK 2` back to back, and the Sender writes frames back to back, so TCP may put two of our messages in one segment (Nagle's algorithm), e.g. `..ACK 3..NAK 2`. That is normal TCP behaviour. Adding `s.setTcpNoDelay(true);` after the socket is created gives one message per segment if you want a cleaner capture.

**The honest point.** Our Selective Repeat runs at the **application layer on top of TCP**. TCP already guarantees in-order, reliable delivery, so frame 2 was never really lost; the Sender just did not write it. That is why Wireshark shows no "TCP Retransmission" warnings and the resent frame is an ordinary segment. Real SR would be at the data link layer or over UDP. (Fun link: TCP's SACK option is a real-world form of selective repeat.)

## 9. Writing it from scratch in the exam

**One base for experiments 5, 6, 7.** Socket setup is identical; only the loop changes.

```java
// Receiver base (server)
ServerSocket ss = new ServerSocket(PORT);
Socket s = ss.accept();
DataInputStream din = new DataInputStream(s.getInputStream());
DataOutputStream dout = new DataOutputStream(s.getOutputStream());
while (true) {
    String msg = din.readUTF();
    if (msg.equals("END")) break;
    // ... parse, buffer, ACK / NAK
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

**SR = GBN Sender with three changes.** If you remember GBN, SR is:
1. add `boolean[] acked = new boolean[n];`
2. in `try`: if `ACK k` then `acked[k] = true`, if `NAK k` then resend frame k (instead of `base = k + 1`)
3. in `catch`: resend only `!acked[i]` frames (instead of `next = base`), and after try/catch slide with `while (base < n && acked[base]) base++;`

Receiver = store, ACK every frame, deliver in order with `while (buffer[expected])`, NAK once for the gap.

**Order to write.** Imports, Receiver (setup, loop with buffer/ACK/deliver/NAK), Sender inputs, setup, window loop, `END`, close. Compile both, Receiver first.

**Common mistakes.**
- Using `base = k + 1` like GBN (that is cumulative; SR ACKs are individual).
- Forgetting the slide loop, so `base` never moves and the sender stops sending new frames.
- `while (acked[base])` without `base < n`: ArrayIndexOutOfBounds at the end.
- Receiver delivering out of order (printing "Delivered 3" before 2 arrived).
- Sending NAK for every out-of-order frame (works, but noisy; `nakSent` keeps it to one).
- Forgetting `lost = -1`, Sender before Receiver, port still in use.

## 10. Viva questions

1. **What is Selective Repeat ARQ?** It is a sliding-window ARQ (automatic resend) where the **receiver keeps frames that arrive out of order** and the **sender resends only the frames that were actually lost**. Example: frames 0–5 sent, frame 2 lost, only frame 2 is resent.
2. **Window sizes in SR?** The **sender and receiver windows are equal**, and each is **at most 2^(m−1)**, half of all sequence numbers (m = number of bits in the sequence number).
3. **Why at most half the sequence space?** So the **receiver's new window never shares numbers with the sender's old window**. Example: m = 2 (numbers 0–3) and window 3: receiver gets 0, 1, 2, now expects {3, 0, 1}. All ACKs are lost, the sender resends old 0, and the receiver **wrongly takes it as the new frame 0**. With window 2 this can't happen.
4. **What is a NAK and why use it?** A NAK is a **negative ACK**: the receiver says **"frame k is missing"**. The sender **resends it straight away instead of waiting for the timer**, so recovery is faster.
5. **Individual vs cumulative ACK?** **Individual** (SR): `ACK k` confirms **only frame k**. **Cumulative** (GBN, TCP): `ACK k` confirms **all frames up to k**.
6. **How many timers in SR?** **One per frame that is still waiting for an ACK**, because each frame may need to be resent on its own. (Our program uses one socket timeout that resends only the frames still without an ACK, which gives the same result.)
7. **What if the last frame is lost?** No later frame arrives, so the receiver **never sees a gap and sends no NAK**. The **sender's timer runs out** and it resends just that frame (Run 2).
8. **What does the receiver do with frames after a gap?** It **stores them in its buffer and ACKs them**, but **delivers them to the upper layer only after the gap is filled**, so the data always comes out in order.
9. **Advantage of SR over GBN?** **Less bandwidth wasted**: frames that arrived fine are **never sent again**. This matters most on noisy or long-distance links.
10. **Disadvantage?** The **receiver is more complex**: it needs **buffer memory**, logic to put frames back in order, and a timer per frame. Also the **window can only be half the sequence space**, smaller than GBN's.
11. **Efficiency of SR?** **Same as GBN when nothing is lost**, and **better than GBN when frames are lost**, because fewer frames are resent.
    ```
                     N           Tp (time for a bit to travel the wire)
    Efficiency = ---------,   a = -------------------------------------
                  1 + 2a          Tt (time to push one frame onto the wire)
    ```
12. **What is the bandwidth-delay product and why does it matter here?** It is **how much data can be "on the wire" at once**: bandwidth × round-trip time. The **window must be at least this big** (N >= 1 + 2a) so the sender never has to stop and wait.
13. **What is piggybacking?** When both sides send data, the **ACK rides inside a data frame going the other way** instead of being sent as its own frame. This **saves bandwidth**.
14. **Why sequence numbers?** So the receiver can **spot duplicates**, **put each buffered frame in the right place**, and so an **ACK or NAK can name exactly which frame** it is talking about.
15. **Which ARQ does TCP use?** **A mix.** It uses **cumulative ACKs and a sliding window like GBN**, but the receiver **keeps out-of-order data**, and the **SACK option** lets the sender resend only the missing pieces, like SR.
16. **Is the loss in your Wireshark capture real?** **No.** TCP never loses data. Our ARQ runs **inside our program on top of TCP**, and the loss is simulated by **not writing the frame**. Wireshark shows our resend as a normal packet.
17. **How is your timer implemented?** With **`socket.setSoTimeout(2000)`**. If `readUTF()` waits 2 seconds with nothing, it throws **`SocketTimeoutException`**, and the catch block **resends only the frames that still have no ACK**.
18. **Stop-and-Wait vs GBN vs SR in one line each?** **Stop-and-Wait**: window 1, wait after every frame. **GBN**: window N, on a loss **resend the lost frame and everything after it**. **SR**: window N, **resend only the lost frame**.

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

Try 5 frames, window size 3, and a lost frame 1. The receiver buffers frames beyond the gap, sends individual ACKs and asks for the missing frame with NAK. The timeout also retries any outstanding unacknowledged frames.

### Walkthrough

The sender uses a `vector<bool>` for the ACK flags. The receiver uses an `array<bool, 100>` for buffered frames, so use up to 100 frames numbered 0 through 99.

### C++ viva questions

**Why check `expected` against the receiver's buffer size before reading `buffer[expected]`?**

After delivering frame 99, `expected` becomes 100 and there is no next slot to read.
