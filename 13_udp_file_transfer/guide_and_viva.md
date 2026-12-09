# Experiment 13: UDP File transfer (Script, Text, Audio, Video)

[Java](#2-how-to-perform-the-practical) Â· [C++](#c-implementation) Â· [Pseudocode](#pseudocode)

**Contents**
1. Aim
2. How to perform the practical
3. Important points / likely questions for this practical
4. The idea in plain English
5. Theory you need
6. Solution (the code)
7. How to run (real test output)
8. Wireshark demo in detail
9. Viva questions

---

## 1. Aim

Write a program using UDP Berkeley Sockets for wired/wireless network to enable file transfer
(Script, Text, Audio and Video one file each) between two machines. Demonstrate the packets
captured traces using Wireshark/Fiddler for traffic analysis tool in peer to peer mode.

---

## 2. How to perform the practical

| Files needed | Tools |
|---|---|
| `Server.java` (receiver) and `Client.java` (sender) from this folder (port **5013**), plus 4 test files: a script, a text file, an audio file, a video file | JDK (Java), two Command Prompt windows, Wireshark |

The lab PCs are **Windows**, so every step below is written for Windows Command Prompt first. "On Mac:" lines are only for the fallback case where you use your own laptop.

### Sample inputs

| When | Where | Type this |
|---|---|---|
| Before running | Command Prompt 2 | make the 4 test files (Step 3) |
| 1st `Enter file path (or exit):` | Command Prompt 2 (client) | `hello.bat` (on Mac: `hello.sh`) |
| 2nd | Command Prompt 2 | `test.txt` |
| 3rd | Command Prompt 2 | `song.wav` |
| 4th | Command Prompt 2 | `clip.mp4` |
| 5th | Command Prompt 2 | `exit` |

### Step 0: Check Java

Open **Command Prompt** (Start menu, type `cmd`, Enter) and run:
```
java -version
javac -version
```
This program uses only basic Java, so it works on **Java 8 or newer**. If you get `'javac' is not recognized`, see the "If something goes wrong" table.

On Mac: same commands in Terminal.

### Step 1: Make a folder

```
mkdir udpfile
cd udpfile
```
Same on Mac.

### Step 2: Create `Server.java` and `Client.java`

1. Open **Notepad** (or VS Code if the lab PC has it).
2. Copy the code from this folder's `Server.java`. **File â†’ Save As**, go to the `udpfile` folder, set **Save as type: All files (\*.\*)**, and type **`Server.java`**. Without "All files", Notepad saves it as `Server.java.txt`.
3. Same for **`Client.java`**.
4. Check with `dir`: you should see `Server.java` and `Client.java`.

The file name must match the class name (`public class Server` â†’ `Server.java`).

On Mac: any editor, or `nano Server.java`. Check with `ls`.

### Step 3: Make the 4 test files

**Windows (Command Prompt, inside `udpfile`):**

Script:
```
echo echo Hello from script > hello.bat
```
Text:
```
echo Hello from CN Lab > test.txt
```
Audio (Windows has built-in sounds):
```
copy C:\Windows\Media\tada.wav song.wav
```
Video: any `.mp4` on the PC. Record 3 to 5 seconds with the **Camera** app (saved in `Pictures\Camera Roll`), or download a small sample `.mp4` (a few MB), or take any short video from `Downloads` / `Videos`. Copy it into the folder (File Explorer copy-paste is easiest) and rename it to `clip.mp4`.

Check all 4 with `dir`. No spaces in the names.

**On Mac:**
```
echo 'echo Hello from script' > hello.sh
echo Hello from CN Lab > test.txt
say -o voice.aiff "Hello from CN Lab"
afconvert -f WAVE -d LEI16 voice.aiff song.wav
```
Video: any short video renamed `clip.mp4`, or a screen recording (Cmd+Shift+5), which is `.mov`, so call it `clip.mov`. Check with `ls -l`.

### Step 4: Compile both

```
javac Server.java Client.java
```
No output means success. Same on Mac.

### Step 5: Open Wireshark and start capturing (BEFORE running the programs)

1. Open **Wireshark**.
2. Double-click the loopback interface:
   - **Windows:** **Adapter for loopback traffic capture** (older name: "Npcap Loopback Adapter"). If it is missing, reinstall Wireshark and on the Npcap screen tick **"Support loopback traffic"**. If you can't install, use two PCs (see below).
   - **On Mac:** **Loopback: lo0**
3. Filter bar: `udp.port == 5013`, press **Enter**. (Note: **udp**, not tcp.)

### Step 6: Start the server FIRST (Command Prompt 1)

```
java Server
```
It prints `UDP server waiting on port 5013...`. If a **Windows Defender Firewall** popup appears, click **Allow access**.

With UDP, if the server isn't running the client gets **no error**; the packets just disappear. So always start the server first.

### Step 7: Start the client and send the 4 files (Command Prompt 2, same folder)

Open a second Command Prompt window, `cd` into the same `udpfile` folder, then:
```
java Client
```
Type the 4 file names one by one, then `exit`.

On Mac: a second Terminal window (Cmd+N), same commands (type `hello.sh` instead of `hello.bat`).

**Command Prompt 2 (client) shows** (packet counts depend on your files):
```
Enter file path (or exit): hello.bat
Sent hello.bat in 1 packets
Enter file path (or exit): test.txt
Sent test.txt in 1 packets
Enter file path (or exit): song.wav
Sent song.wav in 45 packets
Enter file path (or exit): clip.mp4
Sent clip.mp4 in 15 packets
Enter file path (or exit): exit
```

**Command Prompt 1 (server) shows** (sizes depend on your files):
```
UDP server waiting on port 5013...
Received hello.bat: 25 of 25 bytes (complete)
Received test.txt: 19 of 19 bytes (complete)
Received song.wav: 45782 of 45782 bytes (complete)
Received clip.mp4: 15063 of 15063 bytes (complete)
```
`(complete)` means bytes received = file size. If any packet were lost it would say `(SOME PACKETS LOST)`. (On Mac, `echo` writes `\n` instead of ` \r\n`, so `hello.sh` is 23 bytes and `test.txt` is 17.)

**ðŸ“¸ Screenshot both windows.** To run again, start `java Server` first again. Use `cls` to clear a window before a clean screenshot (Mac: `clear`).

### Step 8: Prove the files arrived correctly

**Windows:**
```
fc /b hello.bat received_hello.bat
fc /b test.txt received_test.txt
fc /b song.wav received_song.wav
fc /b clip.mp4 received_clip.mp4
received_hello.bat
```
Each `fc` must say `FC: no differences encountered`, and the received script runs and prints `Hello from script`. You can also compare hashes, e.g. `certutil -hashfile song.wav SHA256` and `certutil -hashfile received_song.wav SHA256`.

Play the media: `start received_song.wav`, `start received_clip.mp4`.

**On Mac:**
```
shasum hello.sh received_hello.sh test.txt received_test.txt song.wav received_song.wav clip.mp4 received_clip.mp4
bash received_hello.sh
open received_clip.mp4
```
Each pair must have the same hash.

**ðŸ“¸ Screenshot the `fc` / hash output.**

### Wireshark: what to show

1. Click the red **Stop** square. With filter `udp.port == 5013`, for each file you see:
   ```
   client -> 5013   Len=9      "hello.bat"     file name (first packet is already data, no handshake)
   client -> 5013   Len=2      "25"            file size, as text
   client -> 5013   Len=25     the script      (readable: echo Hello from script)
   client -> 5013   Len=3      "END"           end of this file
   ...
   client -> 5013   Len=8      "song.wav"
   client -> 5013   Len=5      "45782"
   client -> 5013   Len=1024   audio chunk     <- many of these, all Len=1024
   client -> 5013   Len=726    last chunk      (smaller)
   client -> 5013   Len=3      "END"
   ... same for clip.mp4 ...
   client -> 5013   Len=4      "exit"
   ```
   The exact numbers depend on your files (on Mac the script is `hello.sh`, Len=8, size 23). The client port is random.
2. Point out: **no SYN, no ACK, no FIN.** Every packet goes one way, client â†’ server. Nothing comes back. That is connectionless UDP.
3. Click a `Len=1024` packet and expand **User Datagram Protocol** in the middle pane: only Source Port, Destination Port, Length (1032 = 8 header + 1024 data), Checksum. **ðŸ“¸ Screenshot.**
4. **Magic bytes:** click the first data packet of each file:
   - script / text: the text itself (`echo Hello from script`, `Hello from CN Lab`)
   - WAV: `RIFF....WAVE`
   - MP4/MOV: `ftyp`
   Quick jump: filter `udp.port == 5013 && frame contains "RIFF"`. **ðŸ“¸ Screenshot.**
5. Click an `END` packet: payload is just `END`. That's our own end-of-file marker, because UDP has no FIN.
6. **Statistics â†’ Conversations â†’ UDP** tab: one conversation, all packets client â†’ server, 0 packets back. **ðŸ“¸ Screenshot.**
7. Optional loss demo: comment out `Thread.sleep(1);` in Client.java, recompile, send a big file. Windows: `fsutil file createnew big.bin 31457280` (30 MB; may need Command Prompt opened with "Run as administrator"). Mac: `dd if=/dev/urandom of=big.bin bs=1m count=30`. The server may print `(SOME PACKETS LOST)`. Without the sleep, big files lose data and nobody gets an error.

### What to say to the examiner

> "UDP has no connection, so there's no handshake. The client sends the file as datagrams: first the name, then the size as text, then the file in 1024-byte packets, and finally an END packet so the server knows the file is finished. The server counts the bytes and compares with the size; here every file says complete and the hashes match. The same code sends a script, text, audio and video, because all files are just bytes. In Wireshark there is no SYN, no ACK and no FIN, all packets go one way, each data packet is Len 1024, and the UDP header is only 8 bytes. Thread.sleep(1) slows the sender so the receiver's buffer doesn't overflow; without it big files lose packets, because UDP has no flow control or retransmission."

### If something goes wrong

| Problem | Fix |
|---|---|
| `'javac' is not recognized as an internal or external command` (Windows) | The JDK is not on PATH. Use the full path, e.g. `"C:\Program Files\Java\jdk-17\bin\javac" Server.java Client.java` and `"C:\Program Files\Java\jdk-17\bin\java" Server` (check the real folder name in `C:\Program Files\Java`). Or ask the lab assistant. |
| Lab PC has Java 8 | Nothing to change. This code uses no Java 11+ methods, so it compiles on Java 8. |
| Client says "Sent" but server shows nothing | Server wasn't running (UDP gives no error), or ports differ. Start `java Server` first, then run the client again. On two PCs, also check the firewall popup was allowed. |
| Windows Defender Firewall popup | Click **Allow access**. On Mac: click **Allow** on "accept incoming network connections?". |
| `Address already in use` / `BindException` | An old server is still running. Close its window or press Ctrl+C. If you can't find it, on Windows run `netstat -ano \| findstr 5013`, note the PID (last column), then `taskkill /PID <pid> /F`. On Mac: `lsof -i :5013`, then `kill <pid>`. Or change `5013` in **both** files, recompile, change the filter. |
| `class Server is public, should be declared in a file named Server.java` | File name doesn't match the class name. Rename it (and make sure it isn't `Server.java.txt`). |
| `Could not find or load main class` | Run `javac` first, from inside the folder. Type `java Client`, not `java Client.java`. |
| `FileNotFoundException` | File not in the folder or wrong name. Check with `dir` (Mac: `ls`). No spaces or quotes in the path. Windows may hide extensions, so the file might really be `clip.mp4.mp4`. |
| `(SOME PACKETS LOST)` | Buffer overflow. Keep `Thread.sleep(1)`, use a smaller file. (Good talking point: this is UDP being unreliable.) |
| Server hangs after a file | The `END` packet was lost or `new String(buf)` was used instead of `new String(p.getData(), 0, p.getLength())`. Use the given code, restart both. |
| Extra bytes at the end of the received file | Sending `buf.length` instead of `n`. Use the given code. |
| Wireshark shows nothing | Filter must be `udp.port == 5013` (not tcp), loopback adapter, capture started before running. |
| No "Adapter for loopback traffic capture" (Windows) | Reinstall Wireshark with Npcap and tick **"Support loopback traffic"**. If not allowed, use two PCs and capture on Wi-Fi/Ethernet. |
| Wireshark "no permission" (Mac) | Install/enable ChmodBPF, then reopen Wireshark. |

### Two PCs (only if the examiner asks for real peer-to-peer)

1. On the receiver (server) PC run `ipconfig` and note the **IPv4 Address** (e.g. `192.168.1.23`). On Mac: `ifconfig en0`.
2. On the sender (client) PC, in `Client.java` change `"127.0.0.1"` to that IP. Compile again.
3. Start the server first. Click **Allow access** on the firewall popup (if you miss it, UDP packets are silently blocked).
4. In Wireshark capture on **Wi-Fi** (or **Ethernet**). Same filter. Loss is more likely on Wi-Fi.

---

## 3. Important points / likely questions for this practical

- **Why no handshake in Wireshark?** Because **UDP is connectionless: it doesn't set up a connection first**. The very first packet already carries data (the file name).
- **How does the server know the file is finished?** **We send our own "END" packet** at the end. The file size we sent at the start is only used to check if anything went missing.
- **What if a packet is lost?** **Nobody is told and nothing is resent.** The file just has a hole, and our server notices only because the byte count is less than the size, so it prints `SOME PACKETS LOST`.
- **Why `Thread.sleep(1)`?** It **slows the sender down a little so the receiver can keep up**. Without it, packets pile up faster than the server reads them and some get dropped. TCP handles this by itself; UDP does not.
- **Why 1024 bytes per packet?** Because **1024 bytes fits easily inside one network frame** (max 1500 bytes on Ethernet/Wi-Fi), so the packet is never split into smaller pieces on the way.
- **UDP header?** It is **only 8 bytes: source port, destination port, length and checksum**. The length counts header + data, so a full chunk shows Length = 8 + 1024 = 1032.
- **Why does the same code work for script, text, audio and video?** Because **every file is just bytes**. The network doesn't care what the bytes mean.
- **Java classes for UDP?** **`DatagramSocket`** is the socket that sends and receives. **`DatagramPacket`** is one packet: the data, its length, and the IP and port it goes to.
- **No listen/accept/connect?** Right. **UDP only uses socket, bind, sendto, recvfrom and close**, because there is no connection to listen for or accept.
- **How would you make it reliable?** **Number each packet, have the receiver send back an ACK, and resend if no ACK comes in time.** That is exactly Stop-and-Wait (experiment 05), and the TFTP protocol works this way.

---

## 4. The idea in plain English

Files: `Server.java` (receiver), `Client.java` (sender), port **5013**. UDP skeleton is in
`../00-socket-basics/README.md`.

In experiment 12 (TCP) we had a phone call: a connection, a stream of bytes, and TCP silently
fixing every loss. UDP is the postal service. There is no connection. Each `send()` is one
envelope (a **datagram**) with the receiver's address written on it. Nobody confirms delivery, and
if the post office is overloaded it simply throws envelopes away.

So to send a file by post, we need our own little plan:

1. Envelope 1: the file name ("clip.mp4").
2. Envelope 2: the file size as text ("708426").
3. Envelopes 3, 4, 5, ...: the file, 1024 bytes per envelope.
4. Last envelope: the word "END", so the receiver knows this file is finished.

The receiver opens envelopes one by one and appends the contents to `received_clip.mp4` until it
sees "END". Then it compares how many bytes it got with the size from envelope 2. If they match,
nothing was lost. If not, it prints "SOME PACKETS LOST". That message is the whole point of the
experiment: **UDP does not guarantee delivery.**

```
  Client (sender, random port)                         Server (receiver, port 5013)
    |                                                        |
    |  (no handshake! the first packet is already data)      |
    |---- [ "clip.mp4" ] --------------------------------->  |  name
    |---- [ "708426" ] ----------------------------------->  |  size
    |---- [ bytes 0..1023 ] ------------------------------>  |  append to file
    |---- [ bytes 1024..2047 ] --------------------------->  |  append
    |---- [ bytes 2048..3071 ] -------X  (lost!)             |  nobody notices
    |---- ...  692 data packets in total ...  ------------>  |
    |---- [ "END" ] -------------------------------------->  |  stop, compare got vs size
    |                                                        |
    |  next file: "hello.sh", "64", [64 bytes], "END"  ---->  |
    |---- [ "exit" ] ------------------------------------->  |  server stops
```

**Why `Thread.sleep(1)` between packets?** A sender can blast packets much faster than the
receiver reads them. The receiver's OS has a small buffer; when it is full, new datagrams are
dropped. Sleeping 1 ms after each 1 KB packet slows the sender to about 1 MB/s, which the receiver
can keep up with. TCP has flow control built in (the window); UDP does not, so we do a crude
version ourselves.

## 5. Theory you need

**UDP primitives:**

| Primitive | Where in our code |
|---|---|
| socket + bind | `new DatagramSocket(5013)` (server). Client: `new DatagramSocket()` with a random port |
| listen / accept / connect | **not used**: UDP has no connections |
| sendto | `ds.send(new DatagramPacket(bytes, length, ip, port))` |
| recvfrom | `ds.receive(p)` (also fills `p.getAddress()`, `p.getPort()`) |
| close | `ds.close()` |

**UDP header (8 bytes only):**

```
 0               16              31
+---------------+---------------+
|  Source Port  |  Dest Port    |
+---------------+---------------+
|  Length       |  Checksum     |
+---------------+---------------+
|  data ...                     |
```

Length = 8 + data length. For a 1024-byte chunk, UDP length = 1032. Compare TCP's 20+ byte header
with sequence numbers, ACKs, window, flags: UDP has none of those, which is why it has no
ordering, no retransmission and no flow control.

**TCP vs UDP for this task:**

| | Exp 12 (TCP) | Exp 13 (UDP) |
|---|---|---|
| Setup | handshake | none, first packet is data |
| Unit | byte stream, we write 4 KB chunks, TCP re-cuts them | each send = exactly one datagram of 1 KB |
| Lost data | retransmitted automatically | gone; file has holes |
| End of file | count bytes using size | our own "END" packet |
| Speed control | TCP window | our `Thread.sleep(1)` |

**Why 1024 bytes per packet?** It fits in one Ethernet/Wi-Fi frame (MTU 1500 = 20 IP + 8 UDP +
up to 1472 data). Bigger datagrams (up to about 64 KB) are allowed but get split into IP fragments,
and losing any one fragment loses the whole datagram.

## Pseudocode

**Server (receiver)**

```cpp
auto socket = bindUdp(5013);
while (true) {
    string name = receiveTextDatagram(socket);
    if (name == "exit") break;
    int64_t size = toInt(receiveTextDatagram(socket)), received = 0;
    auto output = openBinaryWriter("received_" + name);
    for (auto bytes : incomingPayloads(socket)) {
        if (bytes == encodeText("END")) break;
        output.write(bytes); received += bytes.size();
    }
    print(received, size, received == size ? "complete" : "size mismatch");
}
```

**Client (sender)**

```cpp
auto socket = openUdp();
auto server = endpoint(serverIp, 5013);
while (true) {
    string path = readLine();
    if (path == "exit") { sendDatagram(socket, server, "exit"); break; }
    auto file = openBinaryReader(path);
    sendDatagram(socket, server, baseName(path));
    sendDatagram(socket, server, toText(file.size()));
    while (auto bytes = file.readChunk(1024))
        sendDatagram(socket, server, bytes);
    sendDatagram(socket, server, "END");
}
```

## 6. Solution

### Server.java (receiver)

```java
import java.io.*;
import java.net.*;

public class Server {
    public static void main(String[] args) throws Exception {
        DatagramSocket ds = new DatagramSocket(5013);      // socket + bind (no listen/accept in UDP)
        System.out.println("UDP server waiting on port 5013...");
        byte[] buf = new byte[1024];

        while (true) {
            DatagramPacket p = new DatagramPacket(buf, buf.length);
            ds.receive(p);                                 // packet 1: file name
            String name = new String(p.getData(), 0, p.getLength());
            if (name.equals("exit")) break;

            p = new DatagramPacket(buf, buf.length);
            ds.receive(p);                                 // packet 2: file size
            long size = Long.parseLong(new String(p.getData(), 0, p.getLength()));

            FileOutputStream fos = new FileOutputStream("received_" + name);
            long got = 0;
            while (true) {                                 // packets 3..n: data, until "END"
                p = new DatagramPacket(buf, buf.length);
                ds.receive(p);
                String text = new String(p.getData(), 0, p.getLength());
                if (text.equals("END")) break;
                fos.write(p.getData(), 0, p.getLength());
                got += p.getLength();
            }
            fos.close();
            System.out.println("Received " + name + ": " + got + " of " + size + " bytes"
                    + (got == size ? " (complete)" : " (SOME PACKETS LOST)"));
        }
        ds.close();
    }
}
```

### Client.java (sender)

```java
import java.io.*;
import java.net.*;
import java.util.Scanner;

public class Client {
    public static void main(String[] args) throws Exception {
        DatagramSocket ds = new DatagramSocket();          // any free port is fine for the client
        InetAddress ip = InetAddress.getByName("127.0.0.1");
        int port = 5013;
        Scanner sc = new Scanner(System.in);

        while (true) {
            System.out.print("Enter file path (or exit): ");
            String path = sc.nextLine();
            if (path.equals("exit")) {
                byte[] b = "exit".getBytes();
                ds.send(new DatagramPacket(b, b.length, ip, port));
                break;
            }
            File f = new File(path);

            byte[] b = f.getName().getBytes();             // packet 1: name
            ds.send(new DatagramPacket(b, b.length, ip, port));
            b = String.valueOf(f.length()).getBytes();     // packet 2: size
            ds.send(new DatagramPacket(b, b.length, ip, port));

            FileInputStream fis = new FileInputStream(f);
            byte[] buf = new byte[1024];
            int n, count = 0;
            while ((n = fis.read(buf)) != -1) {            // packets 3..n: 1 KB chunks
                ds.send(new DatagramPacket(buf, n, ip, port));
                count++;
                Thread.sleep(1);                           // slow down so receiver keeps up
            }
            fis.close();

            b = "END".getBytes();                          // last packet: END marker
            ds.send(new DatagramPacket(b, b.length, ip, port));
            System.out.println("Sent " + f.getName() + " in " + count + " packets");
        }
        ds.close();
    }
}
```

### Walkthrough, block by block

1. **Sockets.** Server: `new DatagramSocket(5013)` binds to the fixed port. Client:
   `new DatagramSocket()` with no port, the OS picks one. `InetAddress.getByName("127.0.0.1")`
   turns the IP text into an address object.
2. **Sending text packets.** `"END".getBytes()` turns a String into bytes; a `DatagramPacket`
   with (bytes, length, ip, port) is one envelope; `ds.send` posts it.
3. **Sending the file.** Read 1024 bytes at a time with `FileInputStream`; send exactly `n`
   bytes as one packet; sleep 1 ms; repeat. Then post "END".
4. **Receiving.** For each receive we make a fresh `DatagramPacket(buf, buf.length)` (an empty
   envelope that can hold 1024 bytes). After `ds.receive(p)`, `p.getLength()` tells how many bytes
   actually came. **Always use getLength()**, never `buf.length`, or you'd write old bytes from
   the previous packet.
5. **Detecting END.** Each data packet is turned into a String and compared with "END". When it
   matches we stop.
6. **Loss check.** `got` adds up the bytes received; if it equals `size`, the file is complete.
7. **exit.** Client sends "exit" as a file name; server breaks out and closes.

Known simplifications (say these if asked, they show understanding):
- If the "END" packet itself is lost, the server keeps waiting and will treat the next file's
  packets as part of this file. A real protocol would add sequence numbers and a timeout
  (`ds.setSoTimeout(...)`).
- Lost packets leave holes but the file is still written, so an mp4 may play with glitches or not
  at all.
- Out-of-order packets would scramble the file; on a LAN this is rare.

## 7. How to run

Terminal 1:
```
cd 13-udp-file-transfer
javac Server.java Client.java
java Server
```

Terminal 2:
```
java Client
```
Then type the four paths, one at a time, then `exit`.

Test files used (made on macOS): `hello.sh` (a 3-line bash script), `notes.txt`, `song.wav`
(`say -o v.aiff "..."` then `afconvert -f WAVE -d LEI16 v.aiff song.wav`), `clip.mp4`
(any short video, e.g. a screen recording).

Real output (typed paths not echoed because input was piped during testing):

Client terminal:
```
Enter file path (or exit): Sent hello.sh in 1 packets
Enter file path (or exit): Sent notes.txt in 1 packets
Enter file path (or exit): Sent song.wav in 158 packets
Enter file path (or exit): Sent clip.mp4 in 692 packets
Enter file path (or exit): 
```

Server terminal:
```
UDP server waiting on port 5013...
Received hello.sh: 64 of 64 bytes (complete)
Received notes.txt: 60 of 60 bytes (complete)
Received song.wav: 160778 of 160778 bytes (complete)
Received clip.mp4: 708426 of 708426 bytes (complete)
```

Hash check (identical = perfect copy):
```
$ shasum hello.sh notes.txt song.wav clip.mp4 received_*
3a1926be975a35d7194883cd107cda5bc2398d15  hello.sh
a0be2955ee2bb3a06a0e2c25d132902af892eb72  notes.txt
93483f9015c50d871c44938cd078530a414b0f37  song.wav
cea397ab28274941ee37386087b2393fbf3cc6f5  clip.mp4
cea397ab28274941ee37386087b2393fbf3cc6f5  received_clip.mp4
3a1926be975a35d7194883cd107cda5bc2398d15  received_hello.sh
a0be2955ee2bb3a06a0e2c25d132902af892eb72  received_notes.txt
93483f9015c50d871c44938cd078530a414b0f37  received_song.wav
```

You can even run the received script: `bash received_hello.sh`.

### Showing UDP loss (great viva demo)

We also tested a 30 MB file (`dd if=/dev/urandom of=big.bin bs=1m count=30`):

- **With** `Thread.sleep(1)`: `Received big.bin: 31457280 of 31457280 bytes (complete)`
  (took about 42 s, since 30,720 packets x about 1.3 ms each).
- **Without** the sleep (line commented out): the sender blasted all packets at full speed and
  the receiver's buffer overflowed:
  `Received big.bin: 14663680 of 31457280 bytes (SOME PACKETS LOST)`. More than half was lost,
  and nobody got an error. TCP would never do this.

Small files (the 4 above) arrived complete even without the sleep on loopback. On real Wi-Fi
between two laptops you are more likely to see loss.

### Peer to peer across two laptops

Same Wi-Fi/hotspot. Receiver laptop: `ifconfig en0 | grep "inet "`. In Client.java replace
`"127.0.0.1"` with that IP, recompile. Start Server first (UDP gives **no error** if the server is
not running; packets just vanish). Click Allow on the macOS firewall prompt. Compare `shasum` on
both laptops.

## 8. Wireshark demo

1. Interface **Loopback: lo0** (one laptop) or **Wi-Fi: en0** (two laptops). Start capture.
2. Send the four files. Stop capture.
3. Filter: `udp.port == 5013`

What to point at:

```
Src port -> Dst port   Length  Info / what to say
54012 -> 5013          8       "hello.sh"   first packet is DATA, no handshake at all
54012 -> 5013          2       "64"         the size, as text
54012 -> 5013          64      the script itself (readable in hex pane: #!/bin/bash ...)
54012 -> 5013          3       "END"
54012 -> 5013          9       "notes.txt"
...
54012 -> 5013          1024    audio/video chunk  (hundreds of these)
...
54012 -> 5013          4       "exit"
```

(Wireshark's Info column shows `Len=` for the payload. Port 54012 is an example.)

- **No SYN/SYN-ACK/ACK at the start** and **no FIN at the end**. Compare with a capture of
  experiment 12: that's the visible difference between connection-oriented and connectionless.
- **No ACK packets at all.** Every packet goes one way: client to server. Nothing comes back.
- Expand **User Datagram Protocol** in the middle pane: only 4 fields: Source Port, Destination
  Port, Length (1032 for a 1024-byte chunk = 8 header + 1024 data), Checksum. Contrast with the
  long TCP header (sequence, ack, flags, window).
- Click the hello.sh data packet: the hex/ASCII pane shows the script text. For the WAV you'll see
  "RIFF....WAVE" in the first data packet; for the MP4 you'll see "ftyp".
- **Statistics > Conversations > UDP:** packet count matches what the client printed
  (e.g. 692 + 3 for the mp4), all in one direction.
- Right-click > **Follow > UDP Stream** shows all the payloads stitched together.
- On Wi-Fi with the sleep removed, you can show that the packet count in Wireshark on the
  sender is higher than what the receiver got.

Fiddler only handles HTTP/HTTPS, so it can't see this UDP traffic; Wireshark can.

## 9. Viva questions

1. **What are the UDP Berkeley primitives?** **socket, bind, sendto, recvfrom and close.** There is no listen, accept or connect, because UDP never builds a connection.
2. **Java classes for UDP?** **`DatagramSocket`** is the socket that sends and receives. **`DatagramPacket`** is one single packet: the data, its length, and the IP and port.
3. **Why no handshake in Wireshark?** Because **UDP is connectionless**. It doesn't ask "are you ready?" first; the very first packet already carries data.
4. **How does the receiver know where the file ends?** **We send our own "END" packet** after the last chunk. The size we sent first is only used to check that nothing was lost.
5. **What happens if a packet is lost?** **Nobody is told and it is not resent**, so the file has a hole. We only find out because the bytes received are fewer than the size.
6. **Why `Thread.sleep(1)`?** It **slows the sender so it doesn't overflow the receiver's buffer**. If packets come faster than the server reads them, the extra ones are dropped. TCP prevents this automatically with its window; UDP has nothing like that.
7. **UDP header fields?** **Source port, destination port, length and checksum, 8 bytes in total.** That's why UDP is so light compared to TCP's 20-byte header.
8. **What does the UDP checksum do?** It **detects if a packet got damaged** on the way. A damaged packet is simply thrown away; it is not fixed or sent again.
9. **Why 1024-byte packets?** Because **it fits inside one Ethernet/Wi-Fi frame** (max 1500 bytes), so the packet is never broken into pieces on the way. If one piece of a split packet is lost, the whole packet is lost.
10. **What is the maximum UDP datagram size?** **65,535 bytes in total**, which leaves **65,507 bytes of data** over IPv4 (65,535 minus 20 for the IP header minus 8 for the UDP header).
11. **Why does a script, text, audio and video all use the same code?** Because **all files are just bytes**; the network doesn't care about the format.
12. **If UDP is unreliable, why use it?** Because it is **fast and light: no connection setup and no waiting for ACKs**. It is used where speed matters more than perfection, like **DNS, live video calls and online games**, or when the program adds its own reliability on top (like TFTP).
13. **How would you make this reliable?** **Give each packet a number, have the receiver send an ACK for it, and resend if no ACK comes in time.** That is Stop-and-Wait or sliding window (experiments 05 to 07), and TFTP does exactly this.
14. **Could packets arrive out of order?** **Yes, UDP does not keep order.** On one LAN it's rare, but if it happened our simple receiver would write the pieces in the wrong order and the file would be scrambled.
15. **What happens if the server isn't running?** With UDP **the packets are just dropped and the sender gets no error**. With TCP you would get "Connection refused".
16. **Why does the client not bind a port?** Because **the OS automatically gives the client a free temporary port** (an ephemeral port). If the server wants to reply, it reads that port from the received packet with `p.getPort()`.

## C++ implementation

Use [`Server.cpp`](Server.cpp) and [`Client.cpp`](Client.cpp). Keep the shared [Socket.h](../Socket.h) in the parent folder. See [C++ socket basics](../00-socket-basics/README.md#c-implementation) for `sendto` and `recvfrom`.

Open a terminal in this experiment folder. The examples use C++17.

### Compile

**Windows (MinGW-w64 g++)**

```powershell
g++ -std=c++17 -pthread Server.cpp -o Server.exe -lws2_32
g++ -std=c++17 -pthread Client.cpp -o Client.exe -lws2_32
```

**Linux (g++)**

```bash
g++ -std=c++17 -pthread Server.cpp -o Server.out
g++ -std=c++17 -pthread Client.cpp -o Client.out
```

### Run

| Program | Windows | Linux |
|---|---|---|
| Terminal 1 (start first) | `.\Server.exe` | `./Server.out` |
| Terminal 2 | `.\Client.exe` | `./Client.out` |

Enter the path to a file. Check the server's `received_` copy and compare the received and advertised byte counts. Type `exit` when you are done.

### Walkthrough

The client sends the name, decimal size, 1 KB chunks and an `END` datagram. It pauses for 1 ms after each chunk using `this_thread::sleep_for`. Use one client at a time. This protocol can lose or reorder datagrams, and a data datagram whose entire payload is `END` is interpreted as the end marker.

### C++ viva questions

**How does the server notice missing bytes?**

It counts the bytes written and compares them with the size in the second datagram. This experiment reports the byte count without sending an acknowledgement or retrying.
