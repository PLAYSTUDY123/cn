# Experiment 10: TCP Say Hello to each other + File transfer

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
- Say Hello to each other
- File transfer

---

## 2. How to perform the practical

| Files needed | Tools |
|---|---|
| `Server.java` and `Client.java` from this folder (port **5010**), plus a small text file `test.txt` | JDK (Java), two Command Prompt windows, Wireshark |

The lab PCs are **Windows**, so every step below is written for Windows Command Prompt first. "On Mac:" lines are only for the fallback case where you use your own laptop.

### Sample inputs

| When | Where | Type this |
|---|---|---|
| Before running | Command Prompt 2 | `echo Hello from CN Lab > test.txt` (makes the test file; same command on Mac) |
| At `Enter file path:` | Command Prompt 2 (client) | `test.txt` |

The hello messages ("Hello from Client!" / "Hello from Server!") are sent automatically. You type only the file name.

### Step 0: Check Java

Open **Command Prompt** (Start menu, type `cmd`, Enter) and run:
```
java -version
javac -version
```
- The code works on Java 8 and newer, so any version is fine.
- If it says `'javac' is not recognized`, see the same table.

On Mac: same two commands in Terminal.

### Step 1: Make a folder

```
mkdir tcpfile
cd tcpfile
```
Same on Mac. Use a new folder for each experiment, because every experiment has its own `Server.java` and `Client.java`.

### Step 2: Create `Server.java` and `Client.java`

1. Open **Notepad** (or VS Code if the lab PC has it).
2. Copy the code from this folder's `Server.java`. **File â†’ Save As**, go to the `tcpfile` folder, set **Save as type: All files (\*.\*)**, and type the name **`Server.java`**. Without "All files", Notepad saves it as `Server.java.txt` and `javac` can't find it.
3. Do the same for **`Client.java`**.
4. Check with `dir`. You should see `Server.java` and `Client.java` (not `.txt`).

The file name must match the class name (`public class Server` â†’ `Server.java`).

On Mac: any editor, or `nano Server.java`. Check with `ls`.

### Step 3: Make the test file

In the same folder:
```
echo Hello from CN Lab > test.txt
type test.txt
```
It prints `Hello from CN Lab`.

On Mac: same `echo` line, then `cat test.txt`.

### Step 4: Compile both

```
javac Server.java Client.java
```
No output means success. You now have `Server.class` and `Client.class` (check with `dir`). Same command on Mac.

### Step 5: Open Wireshark and start capturing (BEFORE running the programs)

1. Open **Wireshark**.
2. Double-click the loopback interface (both programs talk to `127.0.0.1`, which only goes through loopback):
   - **Windows:** **Adapter for loopback traffic capture** (older name: "Npcap Loopback Adapter"). If it is not in the list, Npcap was installed without loopback support: reinstall Wireshark, and on the Npcap screen tick **"Support loopback traffic"**. If you can't install on the lab PC, tell the examiner and use two PCs on the Wi-Fi/LAN instead (see "Two PCs" below).
   - **On Mac:** **Loopback: lo0**
3. In the filter bar type `tcp.port == 5010` and press **Enter**.

### Step 6: Start the server (Command Prompt 1)

```
java Server
```
It prints `Server waiting on port 5010...` and waits. If a **Windows Defender Firewall** popup appears, click **Allow access**.

### Step 7: Start the client (Command Prompt 2, same folder)

Open a second Command Prompt window and `cd` into the same `tcpfile` folder. Then:
```
java Client
```
The hello exchange happens by itself. At `Enter file path:` type `test.txt` and press Enter.

On Mac: two Terminal windows (Cmd+N), same commands.

**Command Prompt 2 (client) shows:**
```
Connected to server
Server says: Hello from Server!
Enter file path: test.txt
Server says: File test.txt received
```

**Command Prompt 1 (server) shows:**
```
Server waiting on port 5010...
Client connected: /127.0.0.1
Client says: Hello from Client!
Saved file as received_test.txt
```
**ðŸ“¸ Screenshot both windows.** Both programs end after one file. To run again, start `java Server` first again. (Use `cls` to clear the window before a clean screenshot. On Mac: `clear`.)

### Step 8: Prove the file arrived correctly

The server saved the copy as `received_test.txt` in the same folder.

**Windows:**
```
type received_test.txt
fc /b test.txt received_test.txt
```
It must say `FC: no differences encountered`. You can also compare hashes:
```
certutil -hashfile test.txt SHA256
certutil -hashfile received_test.txt SHA256
```
Both hash lines must be the same.

**On Mac:**
```
cat received_test.txt
shasum test.txt received_test.txt
```

**ðŸ“¸ Screenshot this.**

### Wireshark: what to show

1. Click the red **Stop** square. With filter `tcp.port == 5010` you'll see about 15 packets:
   ```
   SYN / SYN,ACK / ACK                          3-way handshake
   PSH,ACK  client -> 5010   Len=20              "Hello from Client!"   (2 + 18)
   ACK      5010 -> client
   PSH,ACK  5010 -> client   Len=20              "Hello from Server!"
   ACK      client -> 5010
   PSH,ACK  client -> 5010   Len=10              file name "test.txt"   (2 + 8)
   PSH,ACK  client -> 5010   Len=21              file content "Hello from CN Lab " + \r\n  (2 + 19)
   PSH,ACK  5010 -> client   Len=24              "File test.txt received"
   FIN,ACK ... FIN,ACK ... ACK                  connection closed
   ```
   The client port (e.g. 51234) is random. The name and content may come in one combined packet (Len=31). On Windows `echo` adds a space and `\r\n`, so the file is 19 bytes; on Mac it is 17 bytes (Len=19). Extra "TCP Window Update" ACKs are normal.
2. Click the first **PSH,ACK** packet. In the bottom pane you see `00 12` then the text `Hello from Client!`. `00 12` is the 2-byte length (18) that `writeUTF` puts before the string. **ðŸ“¸ Screenshot.**
3. Click the packet with the file content. The text `Hello from CN Lab` is visible in the bottom pane. For a text file the "magic bytes" are just the text itself. This proves the file travels as plain, unencrypted bytes. **ðŸ“¸ Screenshot.**
4. Right-click any packet â†’ **Follow â†’ TCP Stream**. The whole conversation shows as text: client side in one colour, server side in another, including the file content. **ðŸ“¸ Screenshot.**
5. Optional: expand **Transmission Control Protocol** in the middle pane to show source/destination port, Seq, Ack, flags.

### What to say to the examiner

> "The server opens port 5010 with ServerSocket and waits in accept(). The client connects with new Socket, which does the 3-way handshake you can see as SYN, SYN-ACK, ACK. First both sides exchange hello messages with writeUTF and readUTF. Then the client reads test.txt, sends the file name and then the content, and the server saves it as received_test.txt. The hashes are identical, so the copy is perfect. In Wireshark each message is a PSH,ACK packet; the 2 extra bytes in front are writeUTF's length, and the file content is readable in plain text because nothing is encrypted. At the end both sides send FIN to close."

### If something goes wrong

| Problem | Fix |
|---|---|
| `'javac' is not recognized as an internal or external command` (Windows) | The JDK is not on PATH. Use the full path, e.g. `"C:\Program Files\Java\jdk-17\bin\javac" Server.java Client.java` and `"C:\Program Files\Java\jdk-17\bin\java" Server` (check the real folder name in `C:\Program Files\Java`). Or ask the lab assistant. |
| `Connection refused` | Server isn't running. Start `java Server` first. |
| Windows Defender Firewall popup | Click **Allow access** (tick Private networks). On Mac: click **Allow** on "accept incoming network connections?". |
| `Address already in use` / `BindException` | An old server is still running. Close its window or press Ctrl+C. If you can't find it, on Windows run `netstat -ano \| findstr 5010`, note the PID (last column), then `taskkill /PID <pid> /F`. On Mac: `lsof -i :5010`, then `kill <pid>`. Or change `5010` in **both** files, recompile, and change the Wireshark filter. |
| `class Server is public, should be declared in a file named Server.java` | The file name doesn't match the class name. Rename the file (and check it isn't `Server.java.txt`: save again with "All files"). |
| `Could not find or load main class` | Run `javac` first, from inside the folder. Type `java Client`, not `java Client.java`. |
| `NoSuchFileException: test.txt` | The file isn't in the folder you ran `java Client` from, or the name is wrong. Check with `dir` (Mac: `ls`). Notepad may have saved it as `test.txt.txt`. |
| Both programs hang | Read/write order doesn't match (both sides reading first), or a missing `flush()`. Use the given code as is. |
| Wireshark shows nothing | Wrong interface (must be the loopback adapter), filter typo, or capture started after the programs ran. |
| No "Adapter for loopback traffic capture" in Wireshark (Windows) | Reinstall Wireshark with Npcap and tick **"Support loopback traffic"**. If not allowed, use two PCs and capture on the Wi-Fi/Ethernet interface. |
| Wireshark "no permission" (Mac) | Install/enable ChmodBPF (it comes with Wireshark), then reopen Wireshark. |

### Two PCs (only if the examiner asks for real peer-to-peer)

1. On the server PC run `ipconfig` and note the **IPv4 Address** of the Wi-Fi or Ethernet adapter, e.g. `192.168.1.23`. (On Mac: `ifconfig en0`.)
2. On the client PC, in `Client.java` change `"127.0.0.1"` to that IP. Compile again.
3. Start the server first. Click **Allow access** on the Windows Firewall popup.
4. In Wireshark capture on **Wi-Fi** (or **Ethernet**), not loopback. Same filter.

---

## 3. Important points / likely questions for this practical

- **Which side starts first?** The **server starts first**. It has to be already waiting in `accept()`, otherwise the client gets "Connection refused".
- **Where is the 3-way handshake in the code?** It happens inside the client's line **`new Socket("127.0.0.1", 5010)`**. The server's `accept()` returns only after the handshake is finished.
- **Why is the hello packet Len=20 for an 18-character message?** Because **`writeUTF` adds 2 bytes in front that hold the length** of the string. The receiver reads those 2 bytes first, so it knows exactly where the string ends.
- **Why send the file name first?** **TCP only carries bytes, not file names.** So we send the name as a separate message, and the server uses it to create the file.
- **Why save it as `received_test.txt`?** So that when both programs run on **one PC, the copy does not overwrite the original** file.
- **How do you prove the file is correct?** **`fc /b` says "no differences"**, or both files give the **same SHA256 hash** with `certutil`. Same hash means every byte is the same.
- **Can you see the file in Wireshark?** Yes. **Nothing is encrypted**, so the text is readable in the packet bytes and in Follow TCP Stream.
- **Why TCP for file transfer?** Because **TCP guarantees every byte arrives, in the right order**. It numbers every byte, the receiver sends back an acknowledgement (ACK), and anything not acknowledged is sent again.
- **Limit of this program?** **One `writeUTF` can carry at most 65535 bytes** (about 64 KB), so this works only for small text files. Big or binary files are sent in chunks with a byte buffer (experiment 12).
- **Why Wireshark and not Fiddler?** **Fiddler only sees web (HTTP/HTTPS) traffic.** Our program sends plain TCP on port 5010, which is not HTTP, so only Wireshark can capture it.

---

## 4. The idea in plain English

Files: `Server.java`, `Client.java` (port **5010**). Read `../00-socket-basics/README.md` first;
this experiment is that skeleton plus about 10 lines.

Two laptops, A (server) and B (client), are on the same Wi-Fi.

Laptop A starts the server. It grabs port 5010 and sits there waiting, like a shopkeeper who has
opened the shutter but has no customer yet. Laptop B runs the client, which "dials" A's IP address
on port 5010. Under the hood TCP does its three-way handshake (SYN, SYN-ACK, ACK) and now there is
a reliable pipe between the two programs.

Through that pipe the conversation goes like this:

```
   Client (B)                                         Server (A)
       |                                                  |
       |-------- connect to 127.0.0.1:5010 -------------->|  accept() returns
       |                                                  |
       |-------- "Hello from Client!" ------------------->|  prints it
       |<------- "Hello from Server!" --------------------|  (hello done both ways)
       |                                                  |
   user types "notes.txt"                                 |
   reads the file into a String                           |
       |-------- "notes.txt"            (file name) ----->|
       |-------- "Hello Student,\n..."    (file content) -->|  writes received_notes.txt
       |<------- "File notes.txt received" ---------------|
       |                                                  |
       |-------- FIN (close) ---------------------------->|  close
```

Why send the name separately? The server needs to know what to call the file it creates. We send
two separate `writeUTF` calls, and the server does two `readUTF` calls in the same order. The
server saves it as `received_notes.txt` so it never overwrites the original if you test on one
laptop.

## 5. Theory you need

**Berkeley primitives used here** (full table in 00-socket-basics):

| Primitive | Where in our code |
|---|---|
| socket + bind + listen | `new ServerSocket(5010)` (server) |
| accept | `ss.accept()` (server) |
| socket + connect | `new Socket("127.0.0.1", 5010)` (client) |
| send | `dout.writeUTF(...)` |
| recv | `din.readUTF()` |
| close | `s.close()` |

**Why TCP for this?** The file must arrive complete and in the right order. TCP guarantees that
with sequence numbers, ACKs and retransmission. If a segment is lost on Wi-Fi, TCP resends it and
our program never even notices.

**writeUTF format.** `writeUTF("Hello from Client!")` sends 2 bytes of length (`00 12` = 18)
followed by the 18 characters. `readUTF()` reads the 2 length bytes, then exactly that many bytes.
This is how the receiver knows where one string ends and the next starts, which matters because
TCP is a byte stream with no message boundaries. Limit: one writeUTF can carry at most 65535
bytes, which is fine for a text file. For big or binary files (audio, video) see experiment 12.

**Ports.** Server port is fixed (5010) so the client knows where to connect. The client gets a
random ephemeral port from the OS (you will see something like 51234 in Wireshark).

## Pseudocode

**Server**

```cpp
auto client = acceptTcp(listenTcp(5010));
print(readText(client));
sendText(client, "Hello from Server!");
string name = readText(client);
string contents = readText(client);
saveTextFile("received_" + name, contents);
sendText(client, "File " + name + " received");
close(client);
```

**Client**

```cpp
auto server = connectTcp(serverIp, 5010);
sendText(server, "Hello from Client!");
print(readText(server));
string path = readLine();
string contents = readTextFile(path);
sendText(server, baseName(path));
sendText(server, contents);
print(readText(server));
close(server);
```

## 6. Solution

### Server.java

```java
import java.io.*;
import java.net.*;
import java.nio.file.*;

public class Server {
    public static void main(String[] args) throws Exception {
        ServerSocket ss = new ServerSocket(5010);          // socket + bind + listen
        System.out.println("Server waiting on port 5010...");
        Socket s = ss.accept();                            // accept (blocks)
        System.out.println("Client connected: " + s.getInetAddress());

        DataInputStream din = new DataInputStream(s.getInputStream());
        DataOutputStream dout = new DataOutputStream(s.getOutputStream());

        // Part 1: say hello to each other
        System.out.println("Client says: " + din.readUTF());
        dout.writeUTF("Hello from Server!");
        dout.flush();

        // Part 2: receive a text file (name, then content)
        String name = din.readUTF();
        String content = din.readUTF();
        Files.write(Paths.get("received_" + name), content.getBytes());
        System.out.println("Saved file as received_" + name);
        dout.writeUTF("File " + name + " received");
        dout.flush();

        s.close();                                         // close
        ss.close();
    }
}
```

### Client.java

```java
import java.io.*;
import java.net.*;
import java.nio.file.*;
import java.util.Scanner;

public class Client {
    public static void main(String[] args) throws Exception {
        Socket s = new Socket("127.0.0.1", 5010);          // socket + connect
        System.out.println("Connected to server");

        DataInputStream din = new DataInputStream(s.getInputStream());
        DataOutputStream dout = new DataOutputStream(s.getOutputStream());
        Scanner sc = new Scanner(System.in);

        // Part 1: say hello to each other
        dout.writeUTF("Hello from Client!");
        dout.flush();
        System.out.println("Server says: " + din.readUTF());

        // Part 2: send a text file (name, then content)
        System.out.print("Enter file path: ");
        String path = sc.nextLine();
        String content = new String(Files.readAllBytes(Paths.get(path)));
        dout.writeUTF(new File(path).getName());
        dout.writeUTF(content);
        dout.flush();
        System.out.println("Server says: " + din.readUTF());

        s.close();
    }
}
```

### Walkthrough, block by block

1. **Imports.** `java.net` for sockets, `java.io` for the data streams, `java.nio.file` for the
   one-line file read/write (`Files.readAllBytes` / `Files.write`).
2. **Opening the connection.** Server: `new ServerSocket(5010)` then `accept()`, which blocks
   until the client connects. Client: `new Socket("127.0.0.1", 5010)`; the TCP handshake happens
   inside this line.
3. **Wrapping the streams.** A socket gives raw byte streams. Wrapping them in
   `DataInputStream`/`DataOutputStream` gives us `readUTF`/`writeUTF` for strings.
4. **Hello part.** Client writes first, server reads first. Then the server writes and the client
   reads. If both sides tried to read first, both would wait forever (deadlock), so the order is
   important.
5. **File part.** Client reads the whole file into a String, sends the file name (`getName()`
   strips the folder part of the path), then the content. Server reads name, reads content,
   writes `received_<name>` in the folder where the server was started, and sends a confirmation.
6. **Close.** `s.close()` sends a TCP FIN. The server also closes its listening socket.

`throws Exception` on main keeps the code short: any error (file not found, connection refused)
just prints a stack trace and stops, which is fine for a lab.

## 7. How to run

Terminal 1 (server first):

```
cd 10-tcp-hello-file-transfer
javac Server.java Client.java
java Server
```

Terminal 2 (same folder, with a `notes.txt` present):

```
java Client
```

Real output from a test run (the typed file path is not echoed because input was piped during
testing; in a real terminal you see `Enter file path: notes.txt`):

Server terminal:
```
Server waiting on port 5010...
Client connected: /127.0.0.1
Client says: Hello from Client!
Saved file as received_notes.txt
```

Client terminal:
```
Connected to server
Server says: Hello from Server!
Enter file path: Server says: File notes.txt received
```

Check the copy is identical:
```
$ cmp notes.txt received_notes.txt && echo IDENTICAL
IDENTICAL
```

Clean up after: `rm *.class received_*`

### Peer to peer across two laptops

1. Both on the same Wi-Fi or mobile hotspot.
2. Server laptop: `ifconfig en0 | grep "inet "` gives e.g. `inet 192.168.1.7`.
3. Client laptop: in Client.java change `"127.0.0.1"` to `"192.168.1.7"`, recompile.
4. Start `java Server` on the server laptop. If macOS asks "accept incoming network
   connections?", click Allow.
5. Run `java Client` on the other laptop. `Client connected:` on the server will now show the
   client laptop's IP.

## 8. Wireshark demo

1. Open Wireshark. Interface: **Loopback: lo0** (one laptop) or **Wi-Fi: en0** (two laptops).
2. Start capture, then run Server and Client.
3. Display filter: `tcp.port == 5010`
4. Stop capture. What to point at, in order:

```
No.  Src port -> Dst port   Flags       Len   What to say
1    51234 -> 5010          [SYN]       0     client asks to connect (handshake 1)
2    5010  -> 51234         [SYN, ACK]  0     server agrees (handshake 2)
3    51234 -> 5010          [ACK]       0     connection established (handshake 3)
4    51234 -> 5010          [PSH, ACK]  20    "Hello from Client!" (2 length bytes + 18 chars)
5    5010  -> 51234         [ACK]       0     server's TCP acknowledges it
6    5010  -> 51234         [PSH, ACK]  20    "Hello from Server!"
...  51234 -> 5010          [PSH, ACK]  ...   file name, then file content
...  5010  -> 51234         [PSH, ACK]  ...   "File notes.txt received"
...  [FIN, ACK] both ways, then final [ACK]   connection teardown
```

(Port 51234 is an example; yours will be a different random number.)

- Click a **PSH, ACK** packet, look at the bottom hex pane: you will see `00 12` then
  `48 65 6c 6c 6f ...` = "Hello...". Point out that the data is sent as **plain text**, anyone on
  the network can read it (no encryption).
- In the middle pane expand **Transmission Control Protocol**: show Source Port, Destination
  Port, Sequence number, Acknowledgment number, Flags, Window.
- Show that the ACK number of the reply = sequence number + payload length of what was received.
- Right-click any packet > **Follow > TCP Stream**: the whole conversation appears, client text in
  one colour, server text in another. The file content is visible here.
- On loopback there may be extra "TCP Window Update" packets; that's normal.

PSH flag means "push this data up to the application now, don't wait to buffer more".

**Why not Fiddler?** Fiddler is an HTTP/HTTPS proxy; it only sees web traffic that goes through it.
Our program speaks raw TCP on port 5010, not HTTP, so Fiddler shows nothing. Wireshark captures
every packet on the interface, so it is the right tool.

## 9. Viva questions

1. **What are TCP Berkeley socket primitives?** They are the **basic socket functions: socket, bind, listen, accept, connect, send, recv, close**. In Java, `new ServerSocket(5010)` does socket + bind + listen, `accept()` waits for a client, `new Socket(ip, port)` does socket + connect, `writeUTF`/`readUTF` are send/recv, and `close()` is close.
2. **Which side is the server here?** The server is **the side that takes a fixed port (5010) and waits** for someone to connect. In code that is the `ServerSocket` + `accept()` side.
3. **Where does the 3-way handshake happen in the code?** Inside the client's line **`new Socket("127.0.0.1", 5010)`**. On the server, `accept()` returns only after the handshake is complete.
4. **Explain the 3-way handshake.** The client sends **SYN** ("I want to connect, my bytes start at number X"). The server replies **SYN-ACK** ("OK, mine start at Y, and I got your X"). The client sends **ACK** ("got your Y"). Now both sides agree on starting numbers and data can flow.
5. **How is the connection closed?** **Each side sends a FIN and the other side ACKs it**, so 4 packets. Sometimes a FIN and an ACK go together, so you see only 3.
6. **What does the PSH flag mean?** PSH means **"give this data to the program right away"**, don't keep it waiting in the buffer for more data.
7. **Why is the hello payload 20 bytes for an 18 character message?** Because **`writeUTF` puts a 2-byte length in front** of the text. 18 characters + 2 length bytes = 20.
8. **Why send the file name first?** **TCP only carries bytes, it has no idea of file names.** So we send the name as its own message, and the server uses it to name the new file.
9. **What if the file is larger than 64 KB?** **`writeUTF` fails** with `UTFDataFormatException`, because its 2-byte length can only count up to 65535. For big files we send the size first, then the bytes in small chunks in a loop (experiment 12).
10. **What is 127.0.0.1?** It is the **loopback address, meaning "this same computer"**. Data sent to it never leaves the PC; it goes through a virtual loopback interface, which is why we capture on the loopback adapter in Wireshark.
11. **How do you run it on two machines?** **Replace 127.0.0.1 in the client with the server PC's IP address** (from `ipconfig` on Windows, `ifconfig` on Mac). Both PCs must be on the same network, and the firewall must allow Java.
12. **Why does the client not specify its own port?** Because **the OS gives the client a free temporary port automatically** (called an ephemeral port, like 51234). Only the server needs a fixed port so that clients know where to find it.
13. **Why TCP and not UDP for file transfer?** **TCP makes sure nothing is lost, nothing is repeated, and everything arrives in order.** UDP just sends packets and does not check, so a file could arrive broken.
14. **What is `flush()`?** `flush()` **sends whatever is waiting in the output buffer right now**. Without it, data might sit in memory and the other side would keep waiting.
15. **Can you see the file contents in Wireshark?** Yes, **because the data is not encrypted**. You can read it in the bottom bytes pane or with Follow TCP Stream.
16. **What is the role of `accept()` returning a new Socket?** **The new socket is only for talking to this one client**, while the `ServerSocket` stays free to listen for more clients.
17. **Why is it called peer to peer if there is a server?** Because **both machines are equal: both send and both receive**. "Server" only means the side that starts first and waits.
18. **Why Wireshark and not Fiddler?** **Fiddler only captures web (HTTP/HTTPS) traffic.** Ours is plain TCP on port 5010, so Wireshark, which captures every packet, is the right tool.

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

Put a UTF-8 text file in this folder. Start the server, run the client, and enter the file path. Check the two hello messages, the file acknowledgement and the server's `received_` copy.

### Walkthrough

The client uses `ifstream` in binary mode to preserve the text file's line endings. The server uses `ofstream` to save it. The name and contents are separate `writeUTF` messages, each limited to 65,535 modified UTF-8 bytes.

### C++ viva questions

**Why does the server read two messages for the file?**

The first message contains the name and the second contains the full text.
