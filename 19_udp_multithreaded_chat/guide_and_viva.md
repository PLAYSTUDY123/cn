# Experiment 19: UDP Multithreaded chat

[Java](#2-how-to-perform-the-practical) · [C++](#c-implementation) · [Pseudocode](#pseudocode)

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

Write a program using UDP Berkeley socket primitives for wired/wireless network for Multithreaded
chat. Demonstrate the packets captured traces using Wireshark/Fiddler for traffic analysis tool
in peer to peer mode.

---

## 2. How to perform the practical

| Files needed | Tools |
|---|---|
| `Server.java` and `Client.java` from this folder (server port **5019**) | JDK (Java), two Command Prompt windows, Wireshark |

The lab PCs are **Windows**, so every step below is written for Windows Command Prompt first. "On Mac:" lines are only for the fallback case where you use your own laptop.

### Sample inputs

Type these in this order (just type and press Enter; there is no prompt). The client sends `joined the chat` by itself when it starts.

| # | Window | Type |
|---|---|---|
| 1 | Command Prompt 2 (client) | `Hello server` |
| 2 | Command Prompt 1 (server) | `Hi, server here` |
| 3 | Command Prompt 1 (server) | `Second message from server` (two in a row from the same side: shows the threads work) |
| 4 | Command Prompt 2 (client) | `How are you?` |
| 5 | Command Prompt 2 (client) | `bye` (ends the chat on both sides) |

Start the client before typing on the server: the server doesn't know the client's address until the client's first packet arrives.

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
mkdir udpchat
cd udpchat
```
Same on Mac.

### Step 2: Create `Server.java` and `Client.java`

1. Open **Notepad** (or VS Code if the lab PC has it).
2. Copy the code from this folder's `Server.java`. **File → Save As**, go to the `udpchat` folder, set **Save as type: All files (\*.\*)**, and type **`Server.java`**. Without "All files", Notepad saves it as `Server.java.txt`.
3. Same for **`Client.java`**.
4. Check with `dir`: you should see `Server.java` and `Client.java`.

The file name must match the class name (`public class Server` → `Server.java`).

On Mac: any editor, or `nano Server.java`. Check with `ls`.

### Step 3: Compile both

```
javac Server.java Client.java
```
No output means success. Same on Mac. (`Server$1.class` and `Client$1.class` are the receiver threads.)

### Step 4: Open Wireshark and start capturing (BEFORE running the programs)

1. Open **Wireshark**.
2. Double-click the loopback interface:
   - **Windows:** **Adapter for loopback traffic capture** (older name: "Npcap Loopback Adapter"). If it is missing, reinstall Wireshark and on the Npcap screen tick **"Support loopback traffic"**. If you can't install, use two PCs (see below).
   - **On Mac:** **Loopback: lo0**
3. Filter bar: `udp.port == 5019`, press **Enter**. (Note: **udp**, not tcp.)

### Step 5: Start the server FIRST (Command Prompt 1)

```
java Server
```
It prints `UDP chat server on port 5019, waiting for client...`. If a **Windows Defender Firewall** popup appears, click **Allow access**.

### Step 6: Start the client (Command Prompt 2)

Open a second Command Prompt window, `cd` into the same `udpchat` folder, then:
```
java Client
```
Client prints `Joined. Start typing (bye to quit).` and the server prints `Client: joined the chat`.

On Mac: a second Terminal window (Cmd+N), same commands.

Tip: put the two windows side by side so one screenshot shows both.

### Step 7: Chat

Type the sample inputs in the order of the table. Your own typed lines also show in your window.

**Command Prompt 1 (server) shows:**
```
UDP chat server on port 5019, waiting for client...
Client: joined the chat
Client: Hello server
Hi, server here
Second message from server
Client: How are you?
Client: bye
Chat ended.
```

**Command Prompt 2 (client) shows:**
```
Joined. Start typing (bye to quit).
Hello server
Server: Hi, server here
Server: Second message from server
How are you?
bye
Chat ended.
```
**📸 Screenshot both windows.** `bye` from either side ends both programs. Use `cls` to clear a window before a clean run (Mac: `clear`).

### Wireshark: what to show

1. Click the red **Stop** square. With filter `udp.port == 5019` you'll see only these packets:
   ```
   client -> 5019   Len=15   "joined the chat"              <- very first packet is data
   client -> 5019   Len=12   "Hello server"
   5019 -> client   Len=15   "Hi, server here"
   5019 -> client   Len=26   "Second message from server"
   client -> 5019   Len=12   "How are you?"
   client -> 5019   Len=3    "bye"
   ```
   The client port is random.
2. **No handshake, no ACKs, no FIN.** Every packet in the list is one chat message. Compare with the TCP chat (experiment 18), which has SYN, ACKs and FIN too.
3. **Each message is its own packet, in both directions, in any order** (two in a row from the server): that's the two threads at work.
4. Click "Hello server". The bottom pane shows exactly `Hello server` with **no length bytes in front** (Len=12 = message length). A datagram keeps its own boundary, so no writeUTF prefix is needed. **📸 Screenshot.**
5. Expand **User Datagram Protocol**: Source Port, Destination Port, Length (8 + 12 = 20), Checksum. That's the whole header. **📸 Screenshot.**
6. **Statistics → Conversations → UDP** tab: one conversation with packets in both directions. **📸 Screenshot.**
7. Optional: right-click → **Follow → UDP Stream** shows the whole chat as text (Wireshark just groups packets with the same IPs and ports; UDP has no real connection).

### What to say to the examiner

> "UDP has no connection, so the server doesn't know who the client is until the client sends something. So the client first sends 'joined the chat', and the server reads the client's IP and port from that packet with getAddress and getPort and replies there. Like the TCP chat, each side has two threads: the main thread reads the keyboard and sends a datagram, and the receiver thread loops on receive and prints. So both can type any time. In Wireshark there's no handshake, no ACK and no FIN; each chat line is one UDP packet in either direction, Len is exactly the message length, and the UDP header is only 8 bytes. If a datagram is lost, that message is just gone."

### If something goes wrong

| Problem | Fix |
|---|---|
| `'javac' is not recognized as an internal or external command` (Windows) | The JDK is not on PATH. Use the full path, e.g. `"C:\Program Files\Java\jdk-17\bin\javac" Server.java Client.java` and `"C:\Program Files\Java\jdk-17\bin\java" Server` (check the real folder name in `C:\Program Files\Java`). Or ask the lab assistant. |
| Lab PC has Java 8 | Nothing to change. This code uses no Java 11+ methods, so it compiles on Java 8. |
| `local variables referenced from an inner class must be final or effectively final` | Only on very old Java (7 or below). Change `DatagramSocket ds = ...` to `final DatagramSocket ds = ...` in both files (and `ip`, `port` in Server.java too). |
| Server never shows `joined the chat` | Server wasn't running when the client started (UDP gives no error), or ports differ. Ctrl+C both, start `java Server` first, then `java Client`. On two PCs, also check the firewall. |
| Windows Defender Firewall popup | Click **Allow access**. If you missed it, UDP packets from the other PC are silently blocked. On Mac: click **Allow** on "accept incoming network connections?". |
| `Address already in use` / `BindException` | An old server is still running. Close its window or press Ctrl+C. If you can't find it, on Windows run `netstat -ano \| findstr 5019`, note the PID (last column), then `taskkill /PID <pid> /F`. On Mac: `lsof -i :5019`, then `kill <pid>`. Or change `5019` in **both** files, recompile, change the filter. |
| `class Server is public, should be declared in a file named Server.java` | File name doesn't match the class name. Rename it (and make sure it isn't `Server.java.txt`). |
| `Could not find or load main class` | Run `javac` first, from inside the folder. Type `java Client`, not `java Client.java`. |
| Server's messages don't reach the client | The client was restarted while the server kept running, so the server still sends to the old random port. Ctrl+C both, start the server first, then the client. |
| Program hangs after `bye` | `System.exit(0)` missing in the receiver thread. Ctrl+C; use the given code. |
| `bye` doesn't end the chat / strange characters | `new String(p.getData())` used without `0, p.getLength()`. Use the given code. |
| Wireshark shows nothing | Filter must be `udp.port == 5019` (not tcp), loopback adapter, capture started before running. |
| No "Adapter for loopback traffic capture" (Windows) | Reinstall Wireshark with Npcap and tick **"Support loopback traffic"**. If not allowed, use two PCs and capture on Wi-Fi/Ethernet. |
| Wireshark "no permission" (Mac) | Install/enable ChmodBPF, then reopen Wireshark. |

### Two PCs (only if the examiner asks for real peer-to-peer)

1. On the server PC run `ipconfig` and note the **IPv4 Address** (e.g. `192.168.1.23`). On Mac: `ifconfig en0`.
2. On the client PC, in `Client.java` change `"127.0.0.1"` to that IP. Compile again. (The server learns the client's IP by itself from the first packet.)
3. Start the server first. Click **Allow access** on the firewall popup.
4. In Wireshark capture on **Wi-Fi** (or **Ethernet**). Same filter.

---

## 3. Important points / likely questions for this practical

- **How does the server know the client's address?** **From the client's first packet.** Every UDP packet carries the sender's IP and port, and the server reads them with **`p.getAddress()` and `p.getPort()`**.
- **Why must the client send first?** Because **the client's port is picked randomly by the OS**, so the server has no idea where to send until a packet from the client arrives. That's why the client sends "joined the chat" at the start.
- **Why multithreading?** Because **`receive()` and `nextLine()` are both blocking**: each one stops the program until data comes. **With two threads**, one waits for incoming packets while the other waits for my typing, so both can happen at once.
- **Can two threads use one DatagramSocket?** **Yes.** One thread sits waiting in `receive()` while the other thread calls `send()` on the same socket.
- **What's different from the TCP chat in Wireshark?** **Only the message packets appear: no SYN, no ACK, no FIN**, and no 2-byte length in front of the text.
- **What if a chat message is lost?** **It's just gone and nobody is told.** TCP would have sent it again.
- **How does the chat end?** **We send the word `bye`**, and both programs exit when they see it. UDP itself has no FIN to close anything.
- **UDP header?** **Only 8 bytes: source port, destination port, length, checksum.**
- **Max message size here?** **1024 bytes, because that's our receive buffer.** A longer message gets cut off.
- **Why use UDP for chat?** It is **fast, with no connection setup and no waiting for ACKs**. Voice and video calls use UDP because a late packet is useless anyway.

---

## 4. The idea in plain English

Files: `Server.java`, `Client.java` (server port **5019**). UDP skeleton is in
`../00-socket-basics/README.md`. Read experiment 18 first; this is the same idea with
`DatagramSocket` instead of a TCP connection.

Same two-worker plan as the TCP chat: a **main thread** that waits on the keyboard and sends, and
a **receiver thread** that waits on the socket and prints. So both people can type at any time.

The new problem with UDP: there's no connection, so there's no `accept()` that tells the server
who the client is. Every packet must carry the destination address, and the server doesn't know
the client's address until the client sends something.

So we add one small rule: **the client speaks first.** As soon as it starts, the client sends
"joined the chat". The server's first `receive()` gets that packet, and the packet itself says
where it came from (`getAddress()` and `getPort()`). The server saves that address and uses it for
every reply. After that, both sides are completely symmetric.

```
   Client (random port, e.g. 61234)                Server (port 5019)
        |                                                |
        |---- "joined the chat" -----------------------> |  receive(): now we know
        |                                                |  client = 127.0.0.1:61234
        |                                                |  start receiver thread
   start receiver thread                                 |
        |                                                |
        |<--- "Hi client, UDP server here" ------------- |  (main thread, typed)
        |---- "Hello server!" -------------------------> |  (receiver thread prints)
        |<--- "No connection, just datagrams" ---------- |
        |---- "bye" -----------------------------------> |  both sides end
```

Each chat line is one datagram. No handshake, no ACKs, no teardown. If a datagram is lost on the
way, that chat line simply never appears, and nobody is told.

## 5. Theory you need

| Primitive | Where in our code |
|---|---|
| socket + bind | `new DatagramSocket(5019)` (server); client `new DatagramSocket()` gets a random port |
| listen / accept / connect | not used in UDP |
| sendto | `ds.send(new DatagramPacket(b, b.length, ip, port))` (main thread) |
| recvfrom | `ds.receive(p)` (receiver thread), sender's address from `p.getAddress()`, `p.getPort()` |
| close | `ds.close()` |

**Threads:** same as experiment 18. `new Thread() { public void run() {...} }` then `start()`.
One `DatagramSocket` can be used by two threads at once: one blocked in `receive()`, the other
calling `send()`.

**Why the client must send first:** with `recvfrom`, the receiver learns the sender's IP and port
from the packet. The server has no other way to find out the client's random port.

**TCP chat vs UDP chat:**

| | Exp 18 (TCP) | Exp 19 (UDP) |
|---|---|---|
| Setup | handshake, `accept()` gives the peer | none; first datagram tells the server who the peer is |
| Each message | a segment in a byte stream, plus ACKs | one independent datagram, no ACK |
| Lost message | retransmitted by TCP | lost forever |
| End | `close()` sends FIN; peer's read fails | nothing on the wire; we rely on the "bye" text |
| Strings | `writeUTF` / `readUTF` | `getBytes()` / `new String(data, 0, length)` |

## Pseudocode

**Server**

```cpp
auto socket = bindUdp(5019);
auto [hello, client] = receiveDatagram(socket);
print(hello);
startThread([&] {
    for (auto msg : incomingDatagrams(socket)) {
        print(msg); if (msg == "bye") endChat();
    }
});
while (auto line = readLineOrEof()) {
    sendDatagram(socket, client, line); if (line == "bye") break;
}
endChat();
```

**Client**

```cpp
auto socket = openUdp();
auto server = endpoint(serverIp, 5019);
sendDatagram(socket, server, "joined the chat");
startThread([&] {
    for (auto msg : incomingDatagrams(socket)) {
        print(msg); if (msg == "bye") endChat();
    }
});
while (auto line = readLineOrEof()) {
    sendDatagram(socket, server, line); if (line == "bye") break;
}
endChat();
```

## 6. Solution

### Server.java

```java
import java.net.*;
import java.util.Scanner;

public class Server {
    public static void main(String[] args) throws Exception {
        DatagramSocket ds = new DatagramSocket(5019);
        System.out.println("UDP chat server on port 5019, waiting for client...");

        // First packet tells us WHO the client is (its IP and port)
        byte[] buf = new byte[1024];
        DatagramPacket first = new DatagramPacket(buf, buf.length);
        ds.receive(first);
        InetAddress ip = first.getAddress();
        int port = first.getPort();
        System.out.println("Client: " + new String(first.getData(), 0, first.getLength()));

        // Thread 2: keeps RECEIVING datagrams in the background
        Thread receiver = new Thread() {
            public void run() {
                try {
                    while (true) {
                        DatagramPacket p = new DatagramPacket(new byte[1024], 1024);
                        ds.receive(p);
                        String msg = new String(p.getData(), 0, p.getLength());
                        System.out.println("Client: " + msg);
                        if (msg.equals("bye")) break;
                    }
                } catch (Exception e) { }
                System.out.println("Chat ended.");
                System.exit(0);
            }
        };
        receiver.start();

        // Thread 1 (main): keeps SENDING what we type
        Scanner sc = new Scanner(System.in);
        while (true) {
            String msg = sc.nextLine();
            byte[] b = msg.getBytes();
            ds.send(new DatagramPacket(b, b.length, ip, port));
            if (msg.equals("bye")) break;
        }
        ds.close();
    }
}
```

### Client.java

```java
import java.net.*;
import java.util.Scanner;

public class Client {
    public static void main(String[] args) throws Exception {
        DatagramSocket ds = new DatagramSocket();
        InetAddress ip = InetAddress.getByName("127.0.0.1");
        int port = 5019;

        // Say hello first, so the server learns our IP and port
        byte[] hi = "joined the chat".getBytes();
        ds.send(new DatagramPacket(hi, hi.length, ip, port));
        System.out.println("Joined. Start typing (bye to quit).");

        // Thread 2: keeps RECEIVING datagrams in the background
        Thread receiver = new Thread() {
            public void run() {
                try {
                    while (true) {
                        DatagramPacket p = new DatagramPacket(new byte[1024], 1024);
                        ds.receive(p);
                        String msg = new String(p.getData(), 0, p.getLength());
                        System.out.println("Server: " + msg);
                        if (msg.equals("bye")) break;
                    }
                } catch (Exception e) { }
                System.out.println("Chat ended.");
                System.exit(0);
            }
        };
        receiver.start();

        // Thread 1 (main): keeps SENDING what we type
        Scanner sc = new Scanner(System.in);
        while (true) {
            String msg = sc.nextLine();
            byte[] b = msg.getBytes();
            ds.send(new DatagramPacket(b, b.length, ip, port));
            if (msg.equals("bye")) break;
        }
        ds.close();
    }
}
```

The receiver thread and the send loop are word-for-word the same in both files (only the
"Client:"/"Server:" label differs). Only the top part differs: the server binds 5019 and waits for
the first packet; the client sends the first packet.

### Walkthrough, block by block

1. **Server socket:** `new DatagramSocket(5019)` binds the fixed port.
2. **First packet (server):** a blocking `receive` waits for the client's "joined the chat".
   From that packet we copy `ip` and `port`; every message we send later goes there.
3. **Client socket and hello:** `new DatagramSocket()` (OS picks the port), then immediately send
   "joined the chat" to 127.0.0.1:5019.
4. **Receiver thread (both):** endless loop: make an empty 1024-byte packet, `receive` into it,
   convert only `getLength()` bytes to a String, print. On "bye" or when the socket is closed
   (exception), print "Chat ended." and exit the program.
5. **Main thread (both):** read a typed line, convert to bytes, wrap in a packet with the peer's
   address, send. On "bye", close the socket, which makes the local receiver thread's `receive`
   throw, so it exits too.

## 7. How to run

Terminal 1:
```
cd 19-udp-multithreaded-chat
javac Server.java Client.java
java Server
```

Terminal 2:
```
java Client
```

Type in either terminal at any time; `bye` ends the chat. (The server can type only after the
client has joined, because before that it doesn't know where to send.)

Real output from a test run. Input was piped with delays to simulate typing; in a real terminal
your own typed lines also show in your window.
Server "typed": `Hi client, UDP server here`, `No connection, just datagrams`, `see you`.
Client "typed": `Hello server!`, `Both of us can type anytime`, `bye`.

Client terminal:
```
Joined. Start typing (bye to quit).
Server: Hi client, UDP server here
Server: No connection, just datagrams
Server: see you
Chat ended.
```

Server terminal:
```
UDP chat server on port 5019, waiting for client...
Client: joined the chat
Client: Hello server!
Client: Both of us can type anytime
Client: bye
Chat ended.
```

### Peer to peer across two laptops

Same Wi-Fi/hotspot. Server laptop: `ifconfig en0 | grep "inet "` (e.g. `192.168.1.7`). In
Client.java replace `"127.0.0.1"` with that IP, recompile. Start the server first (if the client's
"joined" packet arrives before the server is running, it's simply lost, and the server will wait
forever; restart the client). Click Allow on the macOS firewall prompt. The server learns the
client laptop's IP automatically from the first packet.

## 8. Wireshark demo

1. Interface **Loopback: lo0** (one laptop) or **Wi-Fi: en0** (two laptops). Start capture.
2. Chat a few lines, then `bye`. Stop capture.
3. Filter: `udp.port == 5019`

What to point at:

```
Src port -> Dst port   Len   Payload
61234 -> 5019          15    "joined the chat"      <- the very first packet is data
5019  -> 61234         26    "Hi client, UDP server here"
61234 -> 5019          13    "Hello server!"
5019  -> 61234         29    "No connection, just datagrams"
...
61234 -> 5019          3     "bye"
```

(61234 is an example of the client's random port.)

- **No handshake, no ACKs, no FIN.** Every packet in the list is an actual chat message. Compare
  with the experiment 18 capture, where for each message there's also an ACK, plus SYN/FIN.
- **Len = exact message length.** No 2-byte prefix like writeUTF in TCP, because a datagram
  keeps its own boundary: one send = one packet = one message.
- Expand **User Datagram Protocol**: Source Port, Destination Port, Length (= 8 + message
  length, e.g. 21 for "Hello server!"), Checksum. That's the whole header.
- The hex pane shows the chat text in plain ASCII.
- **Follow > UDP Stream** shows the whole conversation (Wireshark groups datagrams with the same
  IP/port pair into a "stream", even though UDP has no real connection).
- **Statistics > Conversations > UDP**: one conversation, packets in both directions.

Fiddler captures only HTTP/HTTPS, so it can't see UDP chat; Wireshark is the right tool.

## 9. Viva questions

1. **How does the server know the client's address in UDP?** **From the first packet the client sends.** Every UDP packet carries the sender's IP and port, and the server reads them with **`p.getAddress()` and `p.getPort()`** (this is what recvfrom gives in C).
2. **Why must the client send first?** Because **the client's port is chosen randomly by the OS**. Until a packet from the client arrives, the server doesn't know where to send.
3. **Why multithreading?** Because **`receive()` and `nextLine()` both block**: each stops the program until data comes. **Two threads** let one wait for the network while the other waits for the keyboard, so you can send and receive at the same time.
4. **Can two threads use the same DatagramSocket?** **Yes.** One thread can wait in `receive()` while the other calls `send()` on the same socket.
5. **What is visible in Wireshark compared to the TCP chat?** **Only the chat packets themselves: no SYN, no ACK, no FIN.** In the TCP chat you also see the handshake, ACKs and closing packets.
6. **What happens if a chat datagram is lost?** **It's simply gone, and neither side knows.** TCP would notice the missing ACK and send it again.
7. **Why no length prefix like writeUTF?** Because **in UDP one packet = one message**. The receiver always gets the whole packet as one piece, and the UDP header already says its length, so we don't need to add one.
8. **What's in the UDP header?** **Source port, destination port, length and checksum: 8 bytes in total.**
9. **How does the chat end?** **We agreed that the word "bye" means stop.** Both programs exit when they see it. UDP itself has no FIN.
10. **What if the server isn't running when the client starts?** **The "joined" packet is silently lost and the client gets no error.** The chat then never starts, so always start the server first.
11. **Can more than one client chat with this server?** **Not in this version; the server only saves the first client's address.** For a group chat, the server would keep a list of every address it has heard from and send each message to all of them.
12. **What is the maximum message size here?** **1024 bytes, because that's our buffer**; anything longer is cut off. UDP itself allows up to 65,507 bytes of data in one packet.
13. **Why would someone use UDP for chat at all?** Because it's **faster: no connection setup and no waiting for ACKs**. Voice and video calls use UDP, because a packet that arrives late is useless anyway.
14. **What does `InetAddress.getByName` do?** It **turns a name or IP text like "127.0.0.1" into an address object** Java can use. If you give a name like "google.com", it looks up the IP using DNS.
15. **What is `getLength()` vs `getData().length`?** **`getLength()` is how many bytes actually arrived**; `getData().length` is just the buffer size (1024). We use `getLength()` so we don't read empty leftover bytes.
16. **Is "Follow UDP Stream" a real connection?** **No.** Wireshark just **groups packets that have the same IPs and ports** so they are easy to read; UDP itself has no connection.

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

Start the server, then run the client. Check that the server prints `joined the chat`. Send a line in each direction, then type `bye`.

### Walkthrough

The server uses `recvfrom` to learn the client's IP and source port from the first datagram. A `thread` receives datagrams while the main thread reads and sends lines. The receiver reads up to 1,024 bytes of each datagram.

### C++ viva questions

**How can the UDP server reply without calling `accept`?**

`recvfrom` fills in the sender's socket address, which the server passes to `sendto` for its replies.
