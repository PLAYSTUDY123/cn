# Experiment 12: TCP Audio file transfer + Video file transfer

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

Write a program using TCP Berkeley socket primitives for wired/wireless network for the following.
Demonstrate the packets captured traces using Wireshark/Fiddler for traffic analysis tool in peer
to peer mode.
- Audio file transfer
- Video file transfer

---

## 2. How to perform the practical

| Files needed | Tools |
|---|---|
| `Server.java` and `Client.java` from this folder (port **5012**), one audio file `song.wav`, one video file `clip.mp4` | JDK (Java), two Command Prompt windows, Wireshark |

The lab PCs are **Windows**, so every step below is written for Windows Command Prompt first. "On Mac:" lines are only for the fallback case where you use your own laptop.

### Sample inputs

| When | Where | Type this |
|---|---|---|
| Before running | Command Prompt 2 | make `song.wav` and `clip.mp4` (Step 3) |
| 1st `Enter file path (or exit):` | Command Prompt 2 (client) | `song.wav` |
| 2nd `Enter file path (or exit):` | Command Prompt 2 | `clip.mp4` |
| 3rd `Enter file path (or exit):` | Command Prompt 2 | `exit` |

Any audio (.mp3, .wav) and any video (.mp4, .mov) works. Just copy it into the folder and give it a short name **with no spaces**.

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
mkdir tcpmedia
cd tcpmedia
```
Same on Mac.

### Step 2: Create `Server.java` and `Client.java`

1. Open **Notepad** (or VS Code if the lab PC has it).
2. Copy the code from this folder's `Server.java`. **File â†’ Save As**, go to the `tcpmedia` folder, set **Save as type: All files (\*.\*)**, and type **`Server.java`**. Without "All files", Notepad saves it as `Server.java.txt`.
3. Same for **`Client.java`**.
4. Check with `dir`: you should see `Server.java` and `Client.java`.

The file name must match the class name (`public class Server` â†’ `Server.java`).

On Mac: any editor, or `nano Server.java`. Check with `ls`.

### Step 3: Put an audio and a video file in the folder

**Audio (Windows):** Windows has built-in sounds. Copy one into the folder:
```
copy C:\Windows\Media\tada.wav song.wav
```
(Any other `.wav` from `C:\Windows\Media` also works, or any `.mp3` you have, renamed to `song.mp3`.)

**Video (Windows):** any `.mp4` on the PC. For example:
- record 3 to 5 seconds with the **Camera** app (it saves to `Pictures\Camera Roll`), or
- download a small sample `.mp4` (a few MB) from the internet, or
- take any short video from `Downloads` / `Videos`.

Copy it into the folder and rename it, e.g.:
```
copy "%USERPROFILE%\Pictures\Camera Roll\WIN_20261208_10_15_00_Pro.mp4" clip.mp4
```
(Use your real file name; easiest is to copy-paste it in File Explorer and rename it to `clip.mp4`.)

Check both files are there and note their sizes:
```
dir
```

**On Mac:**
- Audio: make a spoken WAV file:
  ```
  say -o voice.aiff "Hello from CN Lab"
  afconvert -f WAVE -d LEI16 voice.aiff song.wav
  ```
- Video: any short video, or a screen recording (Cmd+Shift+5). That one is `.mov`, so call it `clip.mov`.
- Check with `ls -l`.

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
3. Filter bar: `tcp.port == 5012`, press **Enter**.

### Step 6: Start the server (Command Prompt 1)

```
java Server
```
It prints `Server waiting on port 5012...`. If a **Windows Defender Firewall** popup appears, click **Allow access**.

### Step 7: Start the client and send both files (Command Prompt 2, same folder)

Open a second Command Prompt window, `cd` into the same `tcpmedia` folder, then:
```
java Client
```
Type `song.wav`, then `clip.mp4`, then `exit`.

On Mac: a second Terminal window (Cmd+N), same commands.

**Command Prompt 2 (client) shows** (your sizes will be different):
```
Connected to server
Enter file path (or exit): song.wav
Sent song.wav (45782 bytes)
Server: OK, got 45782 bytes
Enter file path (or exit): clip.mp4
Sent clip.mp4 (15063 bytes)
Server: OK, got 15063 bytes
Enter file path (or exit): exit
```

**Command Prompt 1 (server) shows:**
```
Server waiting on port 5012...
Client connected: /127.0.0.1
Received song.wav (45782 bytes) -> received_song.wav
Received clip.mp4 (15063 bytes) -> received_clip.mp4
```
**ðŸ“¸ Screenshot both windows.** To run again, start `java Server` first again. Use `cls` to clear a window before a clean screenshot (Mac: `clear`).

### Step 8: Prove the files arrived correctly

**Windows:**
```
fc /b song.wav received_song.wav
fc /b clip.mp4 received_clip.mp4
```
Each must say `FC: no differences encountered`. You can also compare hashes:
```
certutil -hashfile song.wav SHA256
certutil -hashfile received_song.wav SHA256
```
The two hash lines must be the same (same for the video).

Then play the copies:
```
start received_song.wav
start received_clip.mp4
```

**On Mac:**
```
shasum song.wav received_song.wav clip.mp4 received_clip.mp4
open received_song.wav
open received_clip.mp4
```
Each original and its `received_` copy must have the same hash.

**ðŸ“¸ Screenshot the `fc` / hash output (and the video playing, if you like).**

### Wireshark: what to show

1. Click the red **Stop** square. With filter `tcp.port == 5012` the order is:
   ```
   SYN / SYN,ACK / ACK                          3-way handshake
   PSH,ACK  client -> 5012   Len=10              file name: 00 08 "song.wav"  (2 + 8)
   PSH,ACK  client -> 5012   Len=8 (or more)     file size: 8 bytes from writeLong
   ACK / PSH,ACK client -> 5012  big Len         the audio bytes, many packets
   ACK      5012 -> client                       server's TCP acknowledges, Ack keeps growing
   PSH,ACK  5012 -> client                       "OK, got 45782 bytes"
   ... the same again for clip.mp4 ...
   PSH,ACK  client -> 5012   Len=6               "exit"
   FIN,ACK ... ACK                               connection closed
   ```
   The size may be in its own packet or joined to the start of the data. Data packets on loopback are big (thousands of bytes each); on Wi-Fi/Ethernet they are about 1460 bytes.
2. **File name and size:** click the first PSH,ACK. The bottom pane shows `00 08 73 6f 6e 67 2e 77 61 76` = length 8 + `song.wav`. The next 8 bytes are the size, e.g. 45782 = `00 00 00 00 00 00 b2 d6`. **ðŸ“¸ Screenshot.**
3. **Magic bytes (proves which file it is):** the first data bytes after the size are the start of the file:
   - WAV: `RIFF....WAVE`
   - MP3: `ID3`
   - MP4/MOV: `ftyp` (at bytes 4 to 7)
   - PNG: `.PNG`, JPG: `FF D8 FF`
   Quick way to jump there: filter `tcp.port == 5012 && frame contains "RIFF"` (or `"ftyp"` for the video). **ðŸ“¸ Screenshot.**
4. **The data flood:** clear back to `tcp.port == 5012`. Point at many clientâ†’server packets with large `Len`, **Seq** increasing each time, and the server's **ACK** packets with growing Ack numbers. That is TCP's reliable, ordered delivery.
5. **Total bytes:** **Statistics â†’ Conversations â†’ TCP** tab. Bytes from client to server â‰ˆ the two file sizes added together (plus header bytes). **ðŸ“¸ Screenshot.**
6. **Bonus (shows the data is unencrypted):** right-click a data packet â†’ **Follow â†’ TCP Stream** â†’ set "Show data as" to **Raw** â†’ choose only the clientâ†’server direction in the dropdown â†’ **Save as**. The saved file holds all the file bytes (with our few name/size bytes in front), so anyone capturing the traffic could rebuild the file.
7. Teardown: **FIN,ACK** at the end after `exit`.

### What to say to the examiner

> "For the network, audio and video are both just bytes, so one program sends any file type. The client first sends the file name with writeUTF and the size with writeLong, then the file in 4 KB chunks using a byte buffer. The server reads exactly that many bytes, so it knows where one file ends and the next file's name begins. The hashes of the original and received files are the same, so the copy is perfect, and the files play. In Wireshark you see the handshake, the name and size, then the first data bytes RIFF/WAVE or ftyp which are the file signatures, then many big data packets with increasing sequence numbers and ACKs coming back, and FIN at the end. Conversations shows the total bytes are about the file sizes."

### If something goes wrong

| Problem | Fix |
|---|---|
| `'javac' is not recognized as an internal or external command` (Windows) | The JDK is not on PATH. Use the full path, e.g. `"C:\Program Files\Java\jdk-17\bin\javac" Server.java Client.java` and `"C:\Program Files\Java\jdk-17\bin\java" Server` (check the real folder name in `C:\Program Files\Java`). Or ask the lab assistant. |
| Lab PC has Java 8 | Nothing to change. This code uses no Java 11+ methods, so it compiles on Java 8. |
| `Connection refused` | Server isn't running. Start `java Server` first. |
| Windows Defender Firewall popup | Click **Allow access**. On Mac: click **Allow** on "accept incoming network connections?". |
| `Address already in use` / `BindException` | An old server is still running. Close its window or press Ctrl+C. If you can't find it, on Windows run `netstat -ano \| findstr 5012`, note the PID (last column), then `taskkill /PID <pid> /F`. On Mac: `lsof -i :5012`, then `kill <pid>`. Or change `5012` in **both** files, recompile, change the filter. |
| `class Server is public, should be declared in a file named Server.java` | File name doesn't match the class name. Rename it (and make sure it isn't `Server.java.txt`). |
| `Could not find or load main class` | Run `javac` first, from inside the folder. Type `java Client`, not `java Client.java`. |
| `FileNotFoundException` | File not in the folder, wrong name, or the name has spaces/quotes. Rename to `song.wav` / `clip.mp4` and check with `dir` (Mac: `ls`). Don't paste a path with quotes. Windows may hide extensions: the file might really be `clip.mp4.mp4`, so check with `dir`. |
| `copy` says "The system cannot find the file specified" | Check the name with `dir C:\Windows\Media\*.wav` and copy one that exists. |
| Hash doesn't match / received file is bigger | Code changed to `dout.write(buf)` instead of `dout.write(buf, 0, n)`. Use the given code. |
| Second file name is garbage | Server reads with `buf.length` instead of `Math.min(buf.length, left)`. Use the given code. |
| Received file is empty or short | `fos.close()` missing. Use the given code. |
| Wireshark is flooded | The video is too big. Use a small one (a few MB). |
| Wireshark shows nothing | Wrong interface (must be the loopback adapter), filter typo, or capture started too late. |
| No "Adapter for loopback traffic capture" (Windows) | Reinstall Wireshark with Npcap and tick **"Support loopback traffic"**. If not allowed, use two PCs and capture on Wi-Fi/Ethernet. |
| Wireshark "no permission" (Mac) | Install/enable ChmodBPF, then reopen Wireshark. |

### Two PCs (only if the examiner asks for real peer-to-peer)

1. On the server PC run `ipconfig` and note the **IPv4 Address** (e.g. `192.168.1.23`). On Mac: `ifconfig en0`.
2. On the client PC, in `Client.java` change `"127.0.0.1"` to that IP. Compile again.
3. Start the server first. Click **Allow access** on the firewall popup.
4. In Wireshark capture on **Wi-Fi** (or **Ethernet**). Same filter. Check the hash on both PCs.

---

## 3. Important points / likely questions for this practical

- **Is the code different for audio and video?** **No. For the network, audio and video are both just bytes**, so the same program sends any file type.
- **Why send the size first?** So **the server knows exactly how many bytes belong to this file**. TCP delivers one continuous flow of bytes with no "end of file" mark, so without the size the server could swallow the next file's name as part of this file.
- **Why `writeLong` for the size?** **An `int` can only count up to about 2 GB**, while a `long` can hold the size of any file.
- **Why a 4 KB byte buffer, not a String?** Two reasons in one: **a String can damage binary data** like audio, and reading in **4 KB pieces means we never load a big video into memory** all at once.
- **Why `write(buf, 0, n)`?** Because **the last piece is usually smaller than 4096 bytes**. `n` says how many bytes are real, so we write only those and not leftover junk.
- **How do you prove the copy is perfect?** **`fc /b` says "no differences"** or the **SHA256 hashes match**, and the received file plays normally.
- **What are magic bytes?** They are **the first few bytes of a file that tell its format**. A WAV starts with `RIFF....WAVE`, an MP3 with `ID3`, an MP4 has `ftyp`. We can see them in Wireshark.
- **Why don't Wireshark packet sizes match our 4 KB writes?** Because **TCP decides the packet size itself, not our program**. It cuts the bytes into pieces of at most the MSS (maximum segment size, about 1460 bytes on Ethernet/Wi-Fi, much bigger on loopback).
- **How does TCP make it reliable?** **It numbers every byte, the receiver sends back ACKs, and anything not ACKed is sent again.** The numbers also put pieces back in the right order, and a checksum catches damaged packets.
- **Why not UDP?** **UDP can lose packets and does not resend them**, and a file needs every single byte (see experiment 13).

---

## 4. The idea in plain English

Files: `Server.java`, `Client.java` (port **5012**). Skeleton is in `../00-socket-basics/README.md`.

The big realisation: **to the network, an audio file and a video file are the same thing: a
long list of bytes.** An .mp3 is 14,750 bytes, an .mp4 is 708,426 bytes. TCP does not know or care
what they mean. So one program that copies bytes correctly can send any file type. We just have
to (a) not treat the bytes as text, and (b) tell the receiver how many bytes to expect.

Think of moving house with a small car. The sofa (the file) is too big to move in one trip, so you
carry it in pieces of fixed size (4096 bytes per trip). Before you start, you phone the new house
and say "the item is called clip.mp4 and it is 708,426 bytes in total". Now the receiver knows the
name to write on the box and exactly when the last piece has arrived.

```
  Client                                                   Server
    |  user types: song.mp3                                  |
    |---- writeUTF("song.mp3") --------------------------->  |  name
    |---- writeLong(14750) ------------------------------->  |  size (8 bytes)
    |---- bytes 0..4095 ---------------------------------->  |  write to received_song.mp3
    |---- bytes 4096..8191 ------------------------------->  |  left = 14750 - 8192 ...
    |---- bytes 8192..12287 ------------------------------>  |
    |---- bytes 12288..14749 (last 2462) ----------------->  |  left = 0, file complete
    |<--- writeUTF("OK, got 14750 bytes") ----------------   |
    |                                                        |
    |  user types: clip.mp4   (same thing again)             |
    |  ...                                                   |
    |  user types: exit                                      |
    |---- writeUTF("exit") -------------------------------->  |  break, close
```

Why do we need the size? Because the connection stays open for the next file. If the server just
"read until the stream ends", it would never stop after the first file, or it would swallow the
next file's name as part of this file. With the size, the server reads **exactly** 14,750 bytes,
stops, and the next `readUTF` correctly gets the next file name.

## 5. Theory you need

| Primitive | Where in our code |
|---|---|
| socket + bind + listen | `new ServerSocket(5012)` |
| accept | `ss.accept()` |
| socket + connect | `new Socket("127.0.0.1", 5012)` |
| send | `dout.writeUTF(name)`, `dout.writeLong(size)`, `dout.write(buf, 0, n)` |
| recv | `din.readUTF()`, `din.readLong()`, `din.read(buf, 0, len)` |
| close | `s.close()` |

**Why bytes and not Strings?** Audio/video contain arbitrary byte values. Converting them to a
String and back (as experiment 10 did for text) corrupts them. So we use `FileInputStream` and
`byte[]`, never `String`.

**Why a 4096-byte buffer?** We don't load a 700 MB movie into memory. We read 4 KB from disk, send
it, read the next 4 KB, and so on. Any size works (1024, 8192); 4096 is a common page size.

**`read()` may return fewer bytes than asked.** `din.read(buf, 0, 4096)` returns how many bytes
actually arrived right now (could be 1000). That's why we always use the returned `n` when writing
to the file, and subtract `n` from `left`.

**TCP segmentation.** We write 4 KB at a time, but TCP decides how to cut the stream into
segments. On Wi-Fi the MSS is about 1448 bytes, so each 4 KB write becomes about 3 segments. On
loopback the MSS is about 16 KB, so you see big segments. The receiver doesn't see our 4 KB
"chunks" at all: it just sees a stream of bytes.

**Verifying integrity.** `shasum file` prints the SHA-1 hash. If even one bit differs, the hash is
completely different. Same hash on both sides = perfect copy.

## Pseudocode

**Server**

```cpp
auto client = acceptTcp(listenTcp(5012));
while (true) {
    string name = readText(client);
    if (name == "exit") break;
    int64_t size = readInt64(client), remaining = size;
    auto output = openBinaryWriter("received_" + name);
    while (remaining > 0) {
        auto bytes = readExactly(client, min(4096, remaining));
        output.write(bytes); remaining -= bytes.size();
    }
    output.close(); sendText(client, "OK, got " + toText(size) + " bytes");
}
```

**Client**

```cpp
auto server = connectTcp(serverIp, 5012);
while (true) {
    string path = readLine();
    if (path == "exit") { sendText(server, "exit"); break; }
    auto file = openBinaryReader(path);
    sendText(server, baseName(path));
    sendInt64(server, file.size());
    while (auto bytes = file.readChunk(4096))
        sendBytes(server, bytes);
    print(readText(server));
}
```

## 6. Solution

### Server.java

```java
import java.io.*;
import java.net.*;

public class Server {
    public static void main(String[] args) throws Exception {
        ServerSocket ss = new ServerSocket(5012);
        System.out.println("Server waiting on port 5012...");
        Socket s = ss.accept();
        System.out.println("Client connected: " + s.getInetAddress());

        DataInputStream din = new DataInputStream(s.getInputStream());
        DataOutputStream dout = new DataOutputStream(s.getOutputStream());

        while (true) {
            String name = din.readUTF();                   // 1. file name
            if (name.equals("exit")) break;
            long size = din.readLong();                    // 2. file size

            FileOutputStream fos = new FileOutputStream("received_" + name);
            byte[] buf = new byte[4096];
            long left = size;
            while (left > 0) {                             // 3. read exactly 'size' bytes
                int n = din.read(buf, 0, (int) Math.min(buf.length, left));
                fos.write(buf, 0, n);
                left -= n;
            }
            fos.close();

            System.out.println("Received " + name + " (" + size + " bytes) -> received_" + name);
            dout.writeUTF("OK, got " + size + " bytes");
            dout.flush();
        }
        s.close();
        ss.close();
    }
}
```

### Client.java

```java
import java.io.*;
import java.net.*;
import java.util.Scanner;

public class Client {
    public static void main(String[] args) throws Exception {
        Socket s = new Socket("127.0.0.1", 5012);
        System.out.println("Connected to server");

        DataInputStream din = new DataInputStream(s.getInputStream());
        DataOutputStream dout = new DataOutputStream(s.getOutputStream());
        Scanner sc = new Scanner(System.in);

        while (true) {
            System.out.print("Enter file path (or exit): ");
            String path = sc.nextLine();
            if (path.equals("exit")) {
                dout.writeUTF("exit");
                break;
            }
            File f = new File(path);
            dout.writeUTF(f.getName());                    // 1. file name
            dout.writeLong(f.length());                    // 2. file size

            FileInputStream fis = new FileInputStream(f);
            byte[] buf = new byte[4096];
            int n;
            while ((n = fis.read(buf)) != -1) {            // 3. the bytes, 4 KB at a time
                dout.write(buf, 0, n);
            }
            fis.close();
            dout.flush();

            System.out.println("Sent " + f.getName() + " (" + f.length() + " bytes)");
            System.out.println("Server: " + din.readUTF());
        }
        s.close();
    }
}
```

### Walkthrough, block by block

1. **Connection:** standard TCP skeleton on port 5012.
2. **Client outer loop:** ask for a path; `exit` tells the server to stop too.
3. **Header:** `f.getName()` (just the file name, no folders) with writeUTF, then `f.length()`
   with writeLong (8 bytes, so files bigger than 2 GB also work).
4. **Client send loop:** `fis.read(buf)` fills up to 4096 bytes from disk and returns how many it
   read, or -1 at end of file. We send exactly `n` bytes with `dout.write(buf, 0, n)`. The last
   chunk is usually smaller than 4096, which is why we must use `n` and not `buf.length`.
5. **Server header:** `readUTF` gets the name (or "exit"), `readLong` gets the size.
6. **Server receive loop:** `left` counts how many bytes are still to come. We never ask for more
   than `left` (that's the `Math.min`), so we don't eat into the next file's header. Each chunk
   goes straight into the `FileOutputStream`.
7. **Acknowledgement:** server replies "OK, got N bytes" so the client knows the file landed.
   (TCP already guarantees delivery; this is an application-level confirmation.)

## 7. How to run

Terminal 1:
```
cd 12-tcp-audio-video-transfer
javac Server.java Client.java
java Server
```

Terminal 2 (give paths to any audio and video file, e.g. something in ~/Music or ~/Movies):
```
java Client
```

Need test files? `say -o voice.aiff "Hello from CN Lab"` makes an audio file on macOS;
`afconvert -f WAVE -d LEI16 voice.aiff song.wav` converts it to WAV. Any .mp4 from your phone
or a screen recording (Cmd+Shift+5) works as the video.

Real output from a test run (files: `song.mp3` 14,750 bytes, `song.wav` 160,778 bytes,
`clip.mp4` 708,426 bytes; typed paths are not echoed because input was piped):

Client terminal:
```
Connected to server
Enter file path (or exit): Sent song.mp3 (14750 bytes)
Server: OK, got 14750 bytes
Enter file path (or exit): Sent song.wav (160778 bytes)
Server: OK, got 160778 bytes
Enter file path (or exit): Sent clip.mp4 (708426 bytes)
Server: OK, got 708426 bytes
Enter file path (or exit): 
```

Server terminal:
```
Server waiting on port 5012...
Client connected: /127.0.0.1
Received song.mp3 (14750 bytes) -> received_song.mp3
Received song.wav (160778 bytes) -> received_song.wav
Received clip.mp4 (708426 bytes) -> received_clip.mp4
```

Integrity check, original vs received (identical hashes = perfect copy):
```
$ shasum song.mp3 song.wav clip.mp4 received_*
6b748c01d87dd8858a1bfd8fa4d09184d3a2cd4c  song.mp3
93483f9015c50d871c44938cd078530a414b0f37  song.wav
cea397ab28274941ee37386087b2393fbf3cc6f5  clip.mp4
cea397ab28274941ee37386087b2393fbf3cc6f5  received_clip.mp4
6b748c01d87dd8858a1bfd8fa4d09184d3a2cd4c  received_song.mp3
93483f9015c50d871c44938cd078530a414b0f37  received_song.wav
```

For the examiner, also just open them: `open received_clip.mp4` plays in QuickTime,
`afplay received_song.mp3` plays the audio.

### Peer to peer across two laptops

Same Wi-Fi or hotspot. Server laptop: `ifconfig en0 | grep "inet "`. Put that IP in Client.java
instead of `"127.0.0.1"`, recompile, start the server first, click Allow on the firewall prompt,
run the client. A video of a few MB takes a second or two on Wi-Fi. Run `shasum` on both laptops
and compare.

## 8. Wireshark demo

1. Interface **Loopback: lo0** (one laptop) or **Wi-Fi: en0** (two laptops). Start capture.
2. Send one audio and one video file. Stop capture.
3. Filter: `tcp.port == 5012`

What to point at:

- **Handshake:** SYN, SYN-ACK, ACK at the top.
- **Header segment:** the first PSH,ACK from the client contains the file name (2 length bytes +
  name) followed by 8 bytes of size. For 14750 the size bytes are `00 00 00 00 00 00 39 9e`
  (0x399e = 14750). Show this in the hex pane.
- **The data flood:** many segments from client to server, each with a large `Len=`. On Wi-Fi it
  is about 1448 per segment; on loopback up to about 16 KB. The hex pane shows binary junk, which
  is the MP3/MP4 data. For an mp4 you can often spot the text `ftyp` near the start of the data,
  which is the MP4 file signature.
- **ACKs:** the server sends ACK segments back, often one ACK for every two data segments
  (delayed ACK). Point at the ACK number increasing.
- **Window:** expand TCP header, show "Window" field: flow control, how much the receiver can
  still accept.
- **Statistics > Conversations > TCP:** shows total bytes in each direction, roughly equal to
  the file sizes plus headers.
- **Statistics > TCP Stream Graphs > Stevens:** sequence number climbing over time = the file
  being sent. Good visual for the examiner.
- **Teardown:** FIN, ACK at the end after "exit".
- Follow > TCP Stream works but shows binary noise for media; better to show it for experiment 10.

Fiddler is only for HTTP/HTTPS; this is raw TCP so Wireshark is the right tool.

## 9. Viva questions

1. **Is there any difference in the code for audio vs video?** **No. Both are just bytes to the network**, so the same program transfers any file type: audio, video, image or PDF.
2. **Why send the file size first?** So **the receiver knows exactly how many bytes belong to this file**. TCP is one continuous flow of bytes with no "file ended" mark, and we reuse the same connection for the next file, so without the size the server can't tell where one file stops.
3. **Why a byte buffer and not reading the whole file?** To **save memory**. Reading a 1 GB video at once needs 1 GB of RAM; reading it in **4 KB pieces** needs only 4 KB.
4. **Why `write(buf, 0, n)`?** Because **the last read usually gets fewer than 4096 bytes**. `n` is the number of real bytes, so we send only those, not old leftover bytes in the buffer.
5. **What does `fis.read(buf)` return?** It returns **how many bytes it read**, or **-1 when the file is finished**. That -1 is how our loop knows to stop.
6. **Why writeLong and not writeInt for the size?** **An `int` can only go up to about 2 GB.** A `long` is big enough for any file.
7. **How do you prove the file arrived correctly?** **Same size and same hash** (`certutil -hashfile ... SHA256` on Windows, `shasum` on Mac), or **`fc /b` says no differences**. Also the received file plays normally.
8. **How does TCP guarantee correctness?** **Every byte is numbered, the receiver sends ACKs, and anything not ACKed is sent again.** The numbers keep the order correct, and a checksum detects damaged packets.
9. **Your 4 KB writes don't match Wireshark segment sizes. Why?** Because **TCP cuts the data into packets by itself**, not by our writes. It makes each packet at most the MSS (largest data that fits in one packet): about 1460 bytes on Ethernet/Wi-Fi, much bigger (around 16 KB or more) on loopback.
10. **What is MSS?** **Maximum Segment Size: the most data one TCP packet can carry.** On normal Ethernet the packet limit (MTU) is 1500 bytes; minus 20 for the IP header and 20 for the TCP header gives **1460 bytes**.
11. **What is the Window field?** It is **how much free space the receiver has left in its buffer**. The sender is not allowed to send more unacknowledged data than this, so a slow receiver is never flooded. This is called **flow control**.
12. **What is a delayed ACK?** The receiver **doesn't ACK every single packet**; it waits a little and **sends one ACK for every two packets**, to reduce traffic.
13. **What would happen with UDP?** **Lost packets would not be resent and could arrive out of order**, so a big file might arrive with missing pieces (see experiment 13).
14. **Why is video streaming often UDP then?** Because in **live video, a late packet is useless anyway**; it's better to skip it and keep playing. But for **downloading a file, like here, we need every byte**, so we use TCP.
15. **What is the file signature?** It is **the first few bytes that identify the file type**. For example `ID3` (or `FF FB`) for MP3, `ftyp` for MP4, `RIFF....WAVE` for WAV.
16. **What if the connection breaks midway?** **`din.read` returns -1 or throws an error, and the received file is incomplete.** A real download program would remember how many bytes it got and resume from there.

## C++ implementation

Use [`Server.cpp`](Server.cpp) and [`Client.cpp`](Client.cpp). Keep the shared [Socket.h](../Socket.h) in the parent folder. See [C++ socket basics](../00-socket-basics/README.md#c-implementation) for `bind`, `listen`, `accept` and `connect`.

Open a terminal in this experiment folder. The examples use C++17.

### Compile

**Windows (MinGW-w64 g++)**

```powershell
g++ -std=c++17 Server.cpp -o Server.exe -lws2_32
g++ -std=c++17 Client.cpp -o Client.exe -lws2_32
```

**Linux (g++)**

```bash
g++ -std=c++17 Server.cpp -o Server.out
g++ -std=c++17 Client.cpp -o Client.out
```

### Run

| Program | Windows | Linux |
|---|---|---|
| Terminal 1 (start first) | `.\Server.exe` | `./Server.out` |
| Terminal 2 | `.\Client.exe` | `./Client.out` |

Enter the path to an audio or video file and check the byte count in the acknowledgement. Compare the original file and the server's `received_` copy. Type `exit` when you are done.

### Walkthrough

The client sends the UTF file name, an eight-byte big-endian size, then the raw data in 4 KB chunks. The server uses `ofstream` in binary mode and calls `readExact` for each chunk, up to the announced size.

### C++ viva questions

**Why send the size before streaming a file over TCP?**

TCP carries a byte stream. The byte count shows exactly where this file ends and the next message can start.
