# Experiment 5: One Bit ARQ (Stop-and-Wait) Sliding Window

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

Write a program to simulate One Bit ARQ of Sliding Window Protocol in peer to peer mode and demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer to peer mode.

---

## 2. How to perform the practical

Files needed: `Receiver.java`, `Sender.java` (both in this folder, also printed in section 6). Port: **5001**.
Tools: Java, two **Command Prompt** windows, Wireshark.
The lab PCs are **Windows**, so every step gives the Windows way first. The "On Mac:" lines are only a fallback if the lab PC doesn't work and you use your own laptop.

### Sample inputs

| Program | It asks | You type | Meaning |
|---|---|---|---|
| Receiver (type this FIRST) | `Which frame's ACK should be lost? (-1 for none):` | `4` | the ACK of frame 4 will be "lost" |
| Sender | `Enter number of frames:` | `6` | frames 0 to 5 |
| Sender | `Which frame should be lost? (-1 for none):` | `2` | frame 2 will be "lost" once |

This one run shows both cases: a lost frame (2) and a lost ACK (4). Type `-1` on both sides for a clean run with no loss.

### Step 1: Make a folder

Open **Command Prompt** (Start menu, type `cmd`, press Enter):
```
cd %USERPROFILE%\Desktop
mkdir stopwait
cd stopwait
```
On Mac (Terminal): `cd ~/Desktop`, then the same `mkdir stopwait` and `cd stopwait`.

### Step 2: Create the two files

1. Open **Notepad** or **VS Code**. (On Mac: VS Code, or `nano Receiver.java`.)
2. Copy the code of `Receiver.java` and save it as **`Receiver.java`** in the `stopwait` folder.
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
3. In the filter bar type `tcp.port == 5001` and press **Enter**.

### Step 5: Start the Receiver and answer its question

**Window 1:**
```
java Receiver
```
It asks first, before it opens the port. Type `4`:
```
Which frame's ACK should be lost? (-1 for none): 4
Waiting for sender on port 5001...
```
Only now is it listening. If a **Windows Defender Firewall** popup appears, click **Allow access**.

### Step 6: Start the Sender

Open a **second Command Prompt** window and go to the same folder: `cd %USERPROFILE%\Desktop\stopwait` (On Mac: a second Terminal, `cd ~/Desktop/stopwait`).

**Window 2:**
```
java Sender
```
Type `6`, then `2`. Watch it: there are two pauses of about 2 seconds (the timer).

Window 2 (Sender):
```
Sent frame 0 (seq 0)
Received ACK 0
Sent frame 1 (seq 1)
Received ACK 1
Frame 2 (seq 0) LOST
TIMEOUT! Resending frame 2
Sent frame 2 (seq 0)
Received ACK 0
Sent frame 3 (seq 1)
Received ACK 1
Sent frame 4 (seq 0)
TIMEOUT! Resending frame 4
Sent frame 4 (seq 0)
Received ACK 0
Sent frame 5 (seq 1)
Received ACK 1
All frames sent.
```
Window 1 (Receiver):
```
Sender connected.
Received frame 0 (seq 0) -> accepted
Sent ACK 0
Received frame 1 (seq 1) -> accepted
Sent ACK 1
Received frame 2 (seq 0) -> accepted
Sent ACK 0
Received frame 3 (seq 1) -> accepted
Sent ACK 1
Received frame 4 (seq 0) -> accepted
ACK 0 LOST
Duplicate frame 4 (seq 0) -> discarded
Sent ACK 0
Received frame 5 (seq 1) -> accepted
Sent ACK 1
Transfer complete.
```
**📸 Screenshot both windows.** Point at: `TIMEOUT! Resending frame 2` (lost frame) and `Duplicate frame 4 ... discarded` (lost ACK, caught by the sequence bit). Use `cls` to clear a window before a fresh run (Mac: `clear`).

### Wireshark: what to point at

1. Click the red **Stop** square.
2. Change the filter to `tcp.port == 5001 && tcp.len > 0`. This hides TCP's empty packets and leaves only our messages.
3. Make the gaps easy to see: **View → Time Display Format → Seconds Since Previous Displayed Packet**. Now the Time column shows the gap before each packet.
4. You should see this sequence:
   ```
   SYN / SYN, ACK / ACK            -> 3-way handshake (visible with the plain filter)
   ..FRAME 0 SEQ 0   (Len=15)      -> to 5001
   ..ACK 0           (Len=7)       -> from 5001
   ..FRAME 1 SEQ 1 / ..ACK 1
   ..FRAME 2 SEQ 0   ⭐ Time ~2.0  -> the resend after the timeout (the first copy was never sent)
   ..ACK 0
   ..FRAME 3 SEQ 1 / ..ACK 1
   ..FRAME 4 SEQ 0                 -> no ACK follows (ACK "lost")
   ..FRAME 4 SEQ 0   ⭐ Time ~2.0  -> same frame again after the timeout
   ..ACK 0
   ..FRAME 5 SEQ 1 / ..ACK 1
   ..END             (Len=5)
   FIN, ACK ... ACK                -> connection closed
   ```
5. Click the second `FRAME 4 SEQ 0` packet. In the bottom pane the right side shows `..FRAME 4 SEQ 0` (the two dots are the 2-byte length `00 0d` that `writeUTF` adds). **📸 Screenshot** with the ~2 s gap visible.
6. To show frame 4 was sent twice: filter `tcp.port == 5001 && frame contains "FRAME 4"`. Two packets. **📸 Screenshot.**
7. Nice extra: right-click a packet → **Follow → TCP Stream** to see the whole conversation as text. **📸 Screenshot.**

Say clearly: the `ACK 0` / `ACK 1` here are **our program's messages**, not TCP's own ACK flags. Also, TCP may sometimes merge two small messages into one packet (e.g. `..ACK 1..END`); that is normal.

### What to say to the examiner

> "In Stop-and-Wait the sender sends one frame and then waits for its ACK before sending the next, so the window size is 1. Each frame carries a 1-bit sequence number that goes 0, 1, 0, 1. The timer is `setSoTimeout(2000)`: if no ACK comes within 2 seconds, `readUTF` throws a timeout and the sender sends the same frame again. I lost frame 2, so the sender timed out and resent it. I also lost the ACK of frame 4. The sender resent frame 4; the receiver saw sequence 0 when it was expecting 1, so it knew it was a copy, threw it away and sent the ACK again. In Wireshark you can see the handshake, each frame followed by its ACK, the 2-second gaps before the resends, frame 4 appearing twice, and the FIN at the end. The loss is simulated by our program, because TCP itself never loses data."

### If something goes wrong

| Problem | Fix |
|---|---|
| `'javac' is not recognized as an internal or external command` (Windows) | The JDK is not on PATH. Use the full path, e.g. `"C:\Program Files\Java\jdk-17\bin\javac" Receiver.java Sender.java` and `"C:\Program Files\Java\jdk-17\bin\java" Receiver` (check the real folder name in `C:\Program Files\Java`), or ask the lab assistant. |
| Windows Defender Firewall popup | Click **Allow access**. (Mac popup "accept incoming network connections?": click **Allow**.) |
| `Connection refused` | Receiver isn't listening yet. Start `java Receiver` and **answer its question first**; it only opens the port after that. |
| `Address already in use` / `BindException` | Old Receiver still running. Windows: `netstat -ano \| findstr 5001`, take the PID (last column), then `taskkill /PID <pid> /F`. On Mac: `lsof -i :5001`, then `kill <pid>`. Or change `5001` in **both** files, compile again, change the Wireshark filter. |
| File saved as `Sender.java.txt` (Notepad) | Save again with "Save as type" = **All files**, or rename: `ren Sender.java.txt Sender.java`. |
| `class Sender is public, should be declared in a file named Sender.java` | File name and class name must match exactly, including capital letters. |
| `Could not find or load main class` | Compile first, run from inside the folder, `java Sender` (not `java Sender.java`). |
| Sender keeps timing out forever | `lost = -1` is missing, so the frame is "lost" every time. |
| A frame gets skipped after a timeout | `i++` must be inside the `try` (only after an ACK arrives). |
| Receiver crashes with `EOFException` at the end | Sender must send `END` before closing. |
| `NumberFormatException` | Wrong `split` index: in `"FRAME 3 SEQ 1"`, `p[1]` is the frame, `p[3]` is the seq. |
| Wireshark shows nothing | Wrong interface (must be the loopback adapter), filter typo, or capture started after the run. |
| No loopback adapter (Windows) / "no permission" (Mac) | Windows: reinstall Wireshark with Npcap and tick "Support loopback traffic". On Mac: enable ChmodBPF. |

The code uses only basic Java, so it compiles on Java 8 too. Port 5001 is fine on Windows and Mac.

### Two laptops (only if the examiner asks for real peer-to-peer)

1. On the receiver machine find its IP: `ipconfig` on Windows (look for **IPv4 Address** under Wi-Fi), `ifconfig en0` on Mac. E.g. `192.168.1.23`.
2. In `Sender.java`, change `"127.0.0.1"` to that IP. Compile again.
3. In Wireshark capture on **Wi-Fi** (not loopback). Same filter.
4. When the Windows Defender Firewall popup asks about Java, click **Allow access** (Mac: **Allow**).

---

## 3. Important points / likely questions for this practical

- **Why "one bit"?** The sender has **only one frame waiting for an ACK at any time** (window = 1). So a **1-bit sequence number, just 0 or 1,** is enough to tell the new frame from the old one.
- **Why do we need sequence numbers?** To **catch duplicates**. If an ACK gets lost, the sender sends the same frame again; the sequence number lets the receiver see **"I already have this one"** and not store it twice.
- **Lost frame: what happens?** **No ACK comes back, the sender's timer runs out, and it sends the same frame again.** Example: frame 2 lost, 2 seconds of silence, frame 2 resent.
- **Lost ACK: what happens?** The sender **times out and resends**. The receiver sees the **old sequence number**, so it **throws the copy away but sends the ACK again**, and the sender can move on.
- **How is the timer made?** With **`s.setSoTimeout(2000)`**. If `readUTF()` gets no ACK within 2 seconds, it throws a **`SocketTimeoutException`**, and the catch block resends the frame.
- **Efficiency?** It is low, because **the sender sits idle while waiting for every ACK**. That's why sliding-window protocols (Go-Back-N, Selective Repeat) send several frames before waiting.
   ```
                     1           Tp (time for a bit to travel the wire)
   Efficiency = ---------,   a = -------------------------------------
                 1 + 2a          Tt (time to push one frame onto the wire)
   ```
- **Is the loss real?** **No, it's simulated.** TCP never loses data, so the program **just skips sending** that frame or ACK. That's why Wireshark shows **no "TCP Retransmission"**; our resend looks like a normal new packet.
- **Our ACK vs TCP ACK?** **Ours is text like `ACK 0` inside the data.** TCP's ACK is a **flag in the TCP header** that TCP sets on its own to confirm bytes.
- **What did Wireshark show?** The **handshake**, then **frame/ACK pairs**, a **~2 second gap before each resent frame**, **frame 4 appearing twice**, then END and FIN.

---

## 4. The idea in plain English

Imagine you are dictating a phone number to a friend over a bad line. You say one digit, then you wait until your friend says "got it". Only then do you say the next digit. If you hear nothing for a while, you assume the digit got lost and you say it again. That is Stop-and-Wait ARQ (ARQ = Automatic Repeat reQuest). The sender has exactly one frame "in flight" at any time, so its window size is 1.

Now a problem. Suppose your friend did hear the digit, but their "got it" was lost. You time out and repeat the digit. Your friend now writes it down twice. To stop this, every frame carries a tiny label, a sequence number that just alternates 0, 1, 0, 1. The receiver remembers which label it expects next. If a frame arrives with the old label, it knows "I already have this one", throws it away, and simply says "got it" again so the sender can move on. One bit is enough for the label because only one frame is ever outstanding. That is why this is called **One Bit** ARQ.

Our demo sends 6 frames. The user tells the Sender "lose frame 2" and tells the Receiver "lose the ACK for frame 4". Here is the story.

**Case A: a frame is lost (frame 2).** Frames 0 and 1 go through normally. Frame 2 never reaches the receiver. The sender waits 2 seconds, hears nothing, its timer fires, and it sends frame 2 again. This time it arrives.

```
   SENDER                                RECEIVER (expects seq 0)
     |                                       |
     |---- FRAME 0 SEQ 0 ------------------->|  accept, now expect 1
     |<--------------------------- ACK 0 ----|
     |---- FRAME 1 SEQ 1 ------------------->|  accept, now expect 0
     |<--------------------------- ACK 1 ----|
     |---- FRAME 2 SEQ 0 ----X  (lost)       |
     |                                       |
   [timer runs out after 2 s]                |
     |---- FRAME 2 SEQ 0 ------------------->|  accept, now expect 1
     |<--------------------------- ACK 0 ----|
     |---- FRAME 3 SEQ 1 ------------------->|  accept, now expect 0
     |<--------------------------- ACK 1 ----|
```

**Case B: an ACK is lost (ACK of frame 4).** Frame 4 arrives and is accepted, but its ACK is lost. The sender times out and resends frame 4. The receiver now expects seq 1 but sees seq 0, so it says "duplicate, discard", and sends ACK 0 again. The sender gets that ACK and moves on to frame 5. Without the sequence bit the receiver would have stored frame 4 twice.

```
   SENDER                                RECEIVER
     |---- FRAME 4 SEQ 0 ------------------->|  accept, now expect 1
     |              X------------ ACK 0 -----|  (ACK lost)
   [timer runs out after 2 s]                |
     |---- FRAME 4 SEQ 0 ------------------->|  seq 0 but expected 1:
     |                                       |  DUPLICATE, discard
     |<--------------------------- ACK 0 ----|  (ACK it again anyway)
     |---- FRAME 5 SEQ 1 ------------------->|  accept
     |<--------------------------- ACK 1 ----|
```

## 5. Theory you need

**Window sizes.** In Stop-and-Wait the sender window is 1 and the receiver window is 1. Sequence numbers need only 1 bit (m = 1), so they go 0, 1, 0, 1. In general a sliding window protocol with m-bit sequence numbers has 2^m numbers (0 to 2^m − 1). The rules are:

- Stop-and-Wait: send window 1, receive window 1, seq numbers 0/1.
- Go-Back-N: send window ≤ 2^m − 1, receive window = 1, cumulative ACK. (If the window were 2^m, after all ACKs are lost the receiver cannot tell new frame 0 from old frame 0.)
- Selective Repeat: send window ≤ 2^(m−1), receive window = same size, receiver buffers out-of-order frames, individual ACK plus NAK. (The two windows must not overlap in sequence space, so at most half the numbers.)

**ACK numbering.** In our code the receiver says `ACK 0` meaning "I got the frame with seq 0". Many textbooks (Forouzan) instead send the number of the *next expected* frame, so they would say `ACK 1` after frame 0. Both are fine, just be ready to say which one you used.

**Efficiency (link utilisation).** Let Tt = transmission time of a frame (frame size / bandwidth) and Tp = propagation delay (distance / speed). Define a = Tp / Tt. The sender is busy for Tt, then idle for 2·Tp waiting for the ACK. So:

```
                         Tt              1
  Efficiency (S&W) = ------------- = ---------
                      Tt + 2·Tp       1 + 2a

                                         N
  Efficiency (GBN / SR, window N) =  ---------    (max 1, i.e. 100%)
                                       1 + 2a
```

Example: Tt = 1 ms, Tp = 10 ms gives a = 10, so S&W efficiency = 1/21, about 4.8%. That waste is exactly why sliding windows (GBN and SR) exist. To keep the pipe full you need N ≥ 1 + 2a, which is the **bandwidth-delay product** idea: the number of frames that "fit" in one round trip.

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
auto [n, dropFrame] = readInputs();
auto socket = connectTcp(receiverIp, 5001);
setReceiveTimeout(socket, 2000);
int frame = 0;
while (frame < n) {
    int seq = frame % 2;
    if (frame == dropFrame) dropFrame = -1;  // simulate loss once
    else sendFrame(socket, frame, seq);
    if (readText(socket) == TIMEOUT) continue;
    ++frame;
}
sendText(socket, "END");
```

**Receiver**

```cpp
int dropAck = readInt(), expected = 0;
auto socket = acceptTcp(listenTcp(5001));
while (true) {
    string msg = readText(socket);
    if (msg == "END") break;
    auto [frame, seq] = parseFrame(msg);
    if (seq == expected) {
        deliver(frame); expected = 1 - expected;
    }  // duplicates still get an ACK
    if (frame == dropAck) dropAck = -1;
    else sendAck(socket, seq);
}
```

## 6. Solution

### Sender.java

```java
import java.io.*;
import java.net.*;
import java.util.Scanner;

public class Sender {

    static final int PORT = 5001;

    public static void main(String[] args) throws Exception {

        Scanner sc = new Scanner(System.in);
        System.out.print("Enter number of frames: ");
        int n = sc.nextInt();
        System.out.print("Which frame should be lost? (-1 for none): ");
        int lost = sc.nextInt();

        Socket s = new Socket("127.0.0.1", PORT);
        DataInputStream din = new DataInputStream(s.getInputStream());
        DataOutputStream dout = new DataOutputStream(s.getOutputStream());
        s.setSoTimeout(2000);              // the timer: wait 2 s for an ACK

        int i = 0;
        while (i < n) {
            int seq = i % 2;               // one bit: 0, 1, 0, 1 ...

            if (i == lost) {
                System.out.println("Frame " + i + " (seq " + seq + ") LOST");
                lost = -1;                 // lose it only once
            } else {
                dout.writeUTF("FRAME " + i + " SEQ " + seq);
                System.out.println("Sent frame " + i + " (seq " + seq + ")");
            }

            try {
                String ack = din.readUTF();
                System.out.println("Received " + ack);
                i++;                       // ACK came, go to next frame
            } catch (SocketTimeoutException e) {
                System.out.println("TIMEOUT! Resending frame " + i);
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
import java.util.Scanner;

public class Receiver {

    static final int PORT = 5001;

    public static void main(String[] args) throws Exception {

        Scanner sc = new Scanner(System.in);
        System.out.print("Which frame's ACK should be lost? (-1 for none): ");
        int lostAck = sc.nextInt();

        ServerSocket ss = new ServerSocket(PORT);
        System.out.println("Waiting for sender on port " + PORT + "...");
        Socket s = ss.accept();
        System.out.println("Sender connected.");
        DataInputStream din = new DataInputStream(s.getInputStream());
        DataOutputStream dout = new DataOutputStream(s.getOutputStream());

        int expected = 0;                  // seq number we expect next (0 or 1)

        while (true) {
            String msg = din.readUTF();    // e.g. "FRAME 3 SEQ 1"
            if (msg.equals("END")) break;

            String[] p = msg.split(" ");
            int frame = Integer.parseInt(p[1]);
            int seq = Integer.parseInt(p[3]);

            if (seq == expected) {
                System.out.println("Received frame " + frame + " (seq " + seq + ") -> accepted");
                expected = 1 - expected;   // flip 0 <-> 1
            } else {
                System.out.println("Duplicate frame " + frame + " (seq " + seq + ") -> discarded");
            }

            if (frame == lostAck) {
                System.out.println("ACK " + seq + " LOST");
                lostAck = -1;              // lose it only once
            } else {
                dout.writeUTF("ACK " + seq);
                System.out.println("Sent ACK " + seq);
            }
        }

        System.out.println("Transfer complete.");
        s.close();
        ss.close();
    }
}
```

### Walkthrough, block by block

**Inputs (both files).** The Sender asks how many frames and which frame to lose. The Receiver asks which frame's ACK to lose. Loss is chosen by the user, not random, so the demo is the same every time and you can predict the output for the examiner. `lost = -1` after the first loss makes sure the retransmission is not lost again.

**Socket setup.** Same as your `ServerTCP`/`ClientTCP`: the Receiver is the server (`ServerSocket(5001)` then `accept()`), the Sender is the client (`new Socket("127.0.0.1", 5001)`). Both wrap the streams in `DataInputStream`/`DataOutputStream` and talk with `writeUTF`/`readUTF`, so every message is one readable string like `FRAME 2 SEQ 0` or `ACK 0`.

**The timer.** `s.setSoTimeout(2000)` makes every `readUTF()` on the Sender give up after 2 seconds by throwing `SocketTimeoutException`. That exception *is* our retransmission timer going off. We chose a real socket timeout instead of just printing "timeout" because it is one line, the 2 second pause is visible when you run it, and it even shows up as a 2 second gap in Wireshark's Time column.

**How a frame gets "lost".** If `i == lost`, the Sender simply does not write the frame. Nothing arrives at the Receiver, so no ACK comes back, so the read times out. This is exactly what a real lost frame looks like to the sender.

**The loop on the Sender.** `i` is the frame number, `seq = i % 2` is the one-bit label. After sending, the Sender blocks on `readUTF()`. If an ACK arrives, `i++` and we move to the next frame. If the timer fires, `i` is not increased, so the loop goes round and the same frame (same seq) is sent again. That is the whole of Stop-and-Wait in one `while` loop.

**The loop on the Receiver.** It splits `"FRAME 4 SEQ 0"` into words, so `p[1]` is the frame number and `p[3]` is the seq bit. If `seq == expected` it is a new frame: accept it and flip `expected` (0 becomes 1, 1 becomes 0). Otherwise it is a duplicate caused by a lost ACK: discard it. In both cases it sends `ACK seq`, because the sender is waiting for that ACK either way. If this frame is the one whose ACK the user chose to lose, it skips the write and prints `ACK LOST` instead.

**Ending.** The Sender sends `END`; the Receiver breaks out of its loop and both close their sockets (this produces the TCP FIN packets you see in Wireshark).

## 7. How to run

Open two Command Prompt windows in this folder (On Mac: two Terminal windows). Receiver first (it is the server), then Sender.

```
REM Window 1
javac Receiver.java
java Receiver

REM Window 2
javac Sender.java
java Sender
```

Real output from a run with 6 frames, frame 2 lost, ACK of frame 4 lost (typed inputs shown after the prompts):

**Sender (Window 2)**

```
Enter number of frames: 6
Which frame should be lost? (-1 for none): 2
Sent frame 0 (seq 0)
Received ACK 0
Sent frame 1 (seq 1)
Received ACK 1
Frame 2 (seq 0) LOST
TIMEOUT! Resending frame 2
Sent frame 2 (seq 0)
Received ACK 0
Sent frame 3 (seq 1)
Received ACK 1
Sent frame 4 (seq 0)
TIMEOUT! Resending frame 4
Sent frame 4 (seq 0)
Received ACK 0
Sent frame 5 (seq 1)
Received ACK 1
All frames sent.
```

**Receiver (Window 1)**

```
Which frame's ACK should be lost? (-1 for none): 4
Waiting for sender on port 5001...
Sender connected.
Received frame 0 (seq 0) -> accepted
Sent ACK 0
Received frame 1 (seq 1) -> accepted
Sent ACK 1
Received frame 2 (seq 0) -> accepted
Sent ACK 0
Received frame 3 (seq 1) -> accepted
Sent ACK 1
Received frame 4 (seq 0) -> accepted
ACK 0 LOST
Duplicate frame 4 (seq 0) -> discarded
Sent ACK 0
Received frame 5 (seq 1) -> accepted
Sent ACK 1
Transfer complete.
```

Notice: the Receiver never even sees the first copy of frame 2 (it was "lost"), and it sees frame 4 twice but keeps it only once. Type `-1` on either side to switch that kind of loss off.

## 8. Wireshark demo

**Same laptop (localhost).**

1. Open Wireshark. Pick **Adapter for loopback traffic capture** on Windows, or **Loopback: lo0** on Mac (traffic to 127.0.0.1 never touches Wi-Fi). If the Windows loopback adapter is missing, reinstall Wireshark with Npcap and tick "Support loopback traffic". If no interfaces show up on macOS, install "ChmodBPF" from the Wireshark installer and reopen.
2. Start the capture (blue shark fin).
3. Run Receiver, then Sender, as above. Stop the capture when "Transfer complete" prints.
4. Display filter: `tcp.port == 5001`. To hide TCP's own empty ACK packets and see only our messages, use `tcp.port == 5001 && tcp.len > 0`.

**Two laptops (true peer to peer).** Connect both to the same Wi-Fi. On the Receiver machine run `ipconfig` on Windows (note the **IPv4 Address** under Wi-Fi) or `ifconfig en0` on Mac (the `inet` address), e.g. 192.168.1.7. In `Sender.java` replace `"127.0.0.1"` with that IP. In Wireshark pick **Wi-Fi** (Mac: **Wi-Fi: en0**) instead of loopback, same filter. Click **Allow access** on the Windows Defender Firewall popup (Mac: click Allow when asked about incoming connections).

**What to point at for the examiner.**

- **3-way handshake**, first three packets: `[SYN]` Sender to 5001, `[SYN, ACK]` back, `[ACK]`. This is the `new Socket(...)` / `accept()` pair.
- **Each frame is one TCP segment with data.** Click a packet with Len > 0 and look at the bytes pane. `writeUTF` sends a 2 byte length then the text, so `FRAME 2 SEQ 0` appears as `00 0d 46 52 41 4d 45 20 32 20 53 45 51 20 30` and the ASCII column shows `..FRAME 2 SEQ 0`.
- **Our ACKs** are separate segments going the other way, payload `..ACK 0`. Do not confuse them with TCP's own `[ACK]` flag packets which have Len = 0.
- **The timeout and retransmission.** Look at the Time column: after `FRAME 1 SEQ 1` / `ACK 1` there is a gap of about 2 seconds, and then `FRAME 2 SEQ 0` appears. Later `FRAME 4 SEQ 0` appears **twice**, 2 seconds apart, because its ACK was "lost".
- Right-click any packet, **Follow > TCP Stream**, to see the whole conversation as text in one window (red = Sender, blue = Receiver). Great for a screenshot.
- **Teardown**: `[FIN, ACK]` packets at the end when both sides call `close()`.

**The honest point (examiners like to ask this).** Our ARQ runs at the **application layer, on top of TCP**. TCP is already reliable, so a frame can never really be lost on this connection. The "loss" is simulated: the Sender just does not send that frame, or the Receiver does not send that ACK. Because of that, Wireshark will **not** show "TCP Retransmission" in red/black; it shows our own application-level resend as a normal new segment. Real Stop-and-Wait lives at the data link layer (or over an unreliable channel like UDP). We used TCP because the experiment list asks for it and the frames are easy to see in Wireshark.

## 9. Writing it from scratch in the exam

**Memorise one base, then add the loop.** All three experiments (5, 6, 7) share the same skeleton. Only the part inside the `while` changes.

```java
// Receiver base (server)
ServerSocket ss = new ServerSocket(PORT);
Socket s = ss.accept();
DataInputStream din = new DataInputStream(s.getInputStream());
DataOutputStream dout = new DataOutputStream(s.getOutputStream());
while (true) {
    String msg = din.readUTF();
    if (msg.equals("END")) break;
    // ... parse, decide, dout.writeUTF("ACK " + x);
}
s.close(); ss.close();

// Sender base (client)
Scanner sc = new Scanner(System.in);   // read n, (w), lost
Socket s = new Socket("127.0.0.1", PORT);
DataInputStream din = new DataInputStream(s.getInputStream());
DataOutputStream dout = new DataOutputStream(s.getOutputStream());
s.setSoTimeout(2000);
// ... send loop with try { din.readUTF() } catch (SocketTimeoutException e) { resend }
dout.writeUTF("END");
s.close();
```

**Order to write it.**
1. Imports (`java.io.*`, `java.net.*`, `java.util.Scanner`) and `main(...) throws Exception`.
2. Receiver socket setup, then its loop. Compile it.
3. Sender Scanner inputs, socket setup, `setSoTimeout`.
4. Sender loop: `seq = i % 2`, lose-or-send, then `try readUTF / catch timeout`.
5. `END` message and closes. Compile both, run Receiver first.

**Common mistakes.**
- Running Sender before Receiver: `Connection refused`.
- Forgetting `i++` only inside the `try` (if you put it after the try/catch, a timeout will skip the frame).
- Forgetting `lost = -1`, so the resent frame is lost forever (infinite timeouts).
- `split(" ")` index wrong: in `"FRAME 3 SEQ 1"`, index 1 is the frame, index 3 is the seq.
- Catching `IOException` before `SocketTimeoutException` (timeout is a subclass, so catch it specifically).
- Port already in use from an old run: kill the old java process (Windows: `netstat -ano | findstr 5001`, then `taskkill /PID <pid> /F`; Mac: `lsof -i :5001`, then `kill <pid>`) or change the port.
- Not sending `END`, so the Receiver crashes with `EOFException` when the Sender closes.

## 10. Viva questions

1. **What is ARQ?** ARQ means **Automatic Repeat reQuest**: the receiver **sends an ACK for every frame it gets**, and if the sender **doesn't get an ACK before its timer runs out, it resends automatically**. The three types are **Stop-and-Wait, Go-Back-N and Selective Repeat**.
2. **Why is it called One Bit sliding window?** The window size is 1, so **only one frame is ever waiting for an ACK**. To tell "new frame" from "same frame again" you only need **two labels, 0 and 1, which fit in one bit**.
3. **Why do we need sequence numbers at all?** To **spot duplicates**. If an ACK is lost, the sender resends the frame; **without a number the receiver would accept the same frame twice**.
4. **Do ACKs need sequence numbers?** **Yes.** If an ACK is **only delayed, not lost**, it might arrive late and the sender could **mistake it for the ACK of the next frame**. With a number on the ACK, the sender knows which frame it belongs to.
5. **What happens when a frame is lost?** **No ACK comes back, the sender's timer runs out, and it resends the same frame with the same sequence number.**
6. **What happens when an ACK is lost?** The sender **times out and resends** the frame. The receiver sees the **old sequence number**, so it **throws the copy away and sends the ACK again**.
7. **How did you implement the timer?** With **`socket.setSoTimeout(2000)`**. If no ACK arrives in 2 seconds, `readUTF()` throws a **`SocketTimeoutException`**, and in the catch block the sender **resends the frame**.
8. **How should the timeout value be chosen?** **A little more than the round-trip time**, the time for a frame to go and its ACK to come back. **Too short** and the sender resends frames that weren't actually lost; **too long** and it wastes time after a real loss.
9. **Efficiency of Stop-and-Wait?** It is **poor on long or fast links**, because after every frame the sender **sits idle for a whole round trip** waiting for the ACK.
   ```
                     1           Tp (time for a bit to travel the wire)
   Efficiency = ---------,   a = -------------------------------------
                 1 + 2a          Tt (time to push one frame onto the wire)
   ```
   Example: Tt = 1 ms, Tp = 10 ms gives a = 10, so efficiency = 1/21, about 5%.
10. **What is the bandwidth-delay product?** It is **how many bits can be "on the wire" at the same time**: bandwidth × round-trip time. Stop-and-Wait **uses only one frame of that space**, which is why sliding windows send many frames before waiting.
11. **What is piggybacking?** When both sides are sending data, the receiver **puts its ACK inside its own outgoing data frame** instead of sending a separate ACK frame. This **saves bandwidth**. Our demo is one-way, so ACKs are sent separately.
12. **What is a NAK?** A **negative acknowledgement**: the receiver **tells the sender directly "frame k is missing, send it again"** instead of waiting for the sender's timer. It is used in Selective Repeat.
13. **Where is Stop-and-Wait used?** In **simple links**, half-duplex links (only one side can talk at a time), old modems and Bluetooth, and in **TFTP**, which sends one block and waits for its ACK.
14. **Which ARQ does TCP use?** **A mix of both.** It uses a sliding window with **cumulative ACKs** like Go-Back-N ("I got everything up to byte X"), but it also **keeps out-of-order data**, and with **SACK** it can resend only the missing parts like Selective Repeat.
15. **Is your simulated loss real? Why don't we see TCP retransmissions in Wireshark?** **No, it's simulated.** TCP never loses data, so our program **just doesn't send** the chosen frame or ACK. Our ARQ runs **on top of TCP at the application layer**, so Wireshark sees our resend as a normal new packet, not a TCP retransmission.
16. **Why TCP and not UDP?** The experiment asks for **TCP peer-to-peer with Wireshark traces**. TCP keeps the code simple and **shows the handshake and FIN** clearly. Over UDP the loss could be real, but the code would be longer.
17. **Which layer does Stop-and-Wait belong to?** The **data link layer**, as part of flow and error control. We **simulate it at the application layer**.
18. **What is the difference between flow control and error control?** **Flow control** stops a **fast sender from flooding a slow receiver** (here: wait for the ACK before sending more). **Error control** **finds and recovers lost or damaged frames** (sequence numbers, timers, resend). Stop-and-Wait ARQ does both.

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

Run once with -1 on both sides. Then choose a lost frame on the sender or a lost ACK on the receiver. After two seconds the sender retries. With a lost ACK, the receiver discards the duplicate frame and acknowledges it again.

### Walkthrough

The sender computes `seq = frame % 2`. The receiver flips its expected sequence bit only after accepting a new frame. `setReceiveTimeout(s, 2000)` sets `SO_RCVTIMEO` so `readUTF` can report a timeout while waiting for an ACK.

### C++ viva questions

**What does the sender catch when `recv` times out?**

The socket helper turns the platform timeout into `SocketTimeout`. The catch block leaves the frame index in place for the next attempt.
