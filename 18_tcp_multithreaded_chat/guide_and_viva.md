# Experiment 18: TCP Multithreaded chat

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

Write a program using TCP Berkeley socket primitives for wired/wireless network for Multithreaded
chat. Demonstrate the packets captured traces using Wireshark/Fiddler for traffic analysis tool
in peer to peer mode.

---

## 2. How to perform the practical

| Files needed | Tools |
|---|---|
| `Server.java` and `Client.java` from this folder (port **5018**) | JDK (Java), two Command Prompt windows, Wireshark |

The lab PCs are **Windows**, so every step below is written for Windows Command Prompt first. "On Mac:" lines are only for the fallback case where you use your own laptop.

### Sample inputs

Type these in this order (just type and press Enter; there is no prompt):

| # | Window | Type |
|---|---|---|
| 1 | Command Prompt 2 (client) | `Hello server` |
| 2 | Command Prompt 1 (server) | `Hi, server here` |
| 3 | Command Prompt 1 (server) | `Second message from server` (two in a row from the same side: shows the threads work) |
| 4 | Command Prompt 2 (client) | `How are you?` |
| 5 | Command Prompt 2 (client) | `bye` (ends the chat on both sides) |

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
mkdir tcpchat
cd tcpchat
```
Same on Mac.

### Step 2: Create `Server.java` and `Client.java`

1. Open **Notepad** (or VS Code if the lab PC has it).
2. Copy the code from this folder's `Server.java`. **File → Save As**, go to the `tcpchat` folder, set **Save as type: All files (\*.\*)**, and type **`Server.java`**. Without "All files", Notepad saves it as `Server.java.txt`.
3. Same for **`Client.java`**.
4. Check with `dir`: you should see `Server.java` and `Client.java`.

The file name must match the class name (`public class Server` → `Server.java`).

On Mac: any editor, or `nano Server.java`. Check with `ls`.

### Step 3: Compile both

```
javac Server.java Client.java
```
No output means success. Same on Mac. (`dir` will also show `Server$1.class` and `Client$1.class`: those are the receiver threads, the anonymous `new Thread() {...}` classes.)

### Step 4: Open Wireshark and start capturing (BEFORE running the programs)

1. Open **Wireshark**.
2. Double-click the loopback interface:
   - **Windows:** **Adapter for loopback traffic capture** (older name: "Npcap Loopback Adapter"). If it is missing, reinstall Wireshark and on the Npcap screen tick **"Support loopback traffic"**. If you can't install, use two PCs (see below).
   - **On Mac:** **Loopback: lo0**
3. Filter bar: `tcp.port == 5018`, press **Enter**.

### Step 5: Start the server (Command Prompt 1)

```
java Server
```
It prints `Chat server waiting on port 5018...`. If a **Windows Defender Firewall** popup appears, click **Allow access**.

### Step 6: Start the client (Command Prompt 2)

Open a second Command Prompt window, `cd` into the same `tcpchat` folder, then:
```
java Client
```
Client prints `Connected to chat server. Start typing (bye to quit).` and the server prints `Client connected. Start typing (bye to quit).`

On Mac: a second Terminal window (Cmd+N), same commands.

Tip: put the two windows side by side (drag one to the left edge of the screen and one to the right) so one screenshot shows both.

### Step 7: Chat

Type the sample inputs in the order of the table. Your own typed lines also show in your window.

**Command Prompt 1 (server) shows:**
```
Chat server waiting on port 5018...
Client connected. Start typing (bye to quit).
Client: Hello server
Hi, server here
Second message from server
Client: How are you?
Client: bye
Chat ended.
```

**Command Prompt 2 (client) shows:**
```
Connected to chat server. Start typing (bye to quit).
Hello server
Server: Hi, server here
Server: Second message from server
How are you?
bye
Chat ended.
```
**📸 Screenshot both windows.** Point at the two server messages in a row: that's only possible because a separate thread is receiving. `bye` from either side ends both programs. Use `cls` to clear a window before a clean run (Mac: `clear`).

### Wireshark: what to show

1. Click the red **Stop** square. With filter `tcp.port == 5018` you'll see:
   ```
   SYN / SYN,ACK / ACK                        handshake, once
   PSH,ACK  client -> 5018   Len=14            "Hello server"               (2 + 12)
   ACK      5018 -> client
   PSH,ACK  5018 -> client   Len=17            "Hi, server here"            (2 + 15)
   ACK      client -> 5018
   PSH,ACK  5018 -> client   Len=28            "Second message from server" (2 + 26)
   ACK      client -> 5018
   PSH,ACK  client -> 5018   Len=14            "How are you?"
   PSH,ACK  client -> 5018   Len=5             "bye"
   FIN,ACK ... FIN,ACK ... ACK                connection closed
   ```
   The client port is random. Extra "TCP Window Update" packets are normal.
2. **Each message is its own PSH,ACK packet**, and they go **both directions** on the same connection, in any order (two in a row from the server). That is full duplex, and it's what the two threads allow.
3. Click the "Hello server" packet. The bottom pane shows `00 0c` then `Hello server`. `00 0c` (= 12) is the length `writeUTF` adds. **📸 Screenshot.**
4. Click a server → client packet to show the other direction. **📸 Screenshot.**
5. Right-click any packet → **Follow → TCP Stream**: the whole chat, client in one colour and server in another. The chat is plain text, so anyone sniffing could read it. **📸 Screenshot.**
6. If asked "where are the threads?": threads are inside the program and are **not visible** in Wireshark. On the wire it's one normal TCP connection.

### What to say to the examiner

> "Reading the keyboard and reading the socket are both blocking calls, so one thread could only do one at a time, like a walkie-talkie. So each side has two threads: the main thread reads what I type and sends it with writeUTF, and a receiver thread loops on readUTF and prints what arrives. Because of that both people can type any time, like the server sending two messages in a row. TCP is full duplex, so both threads use the same socket at once. In Wireshark there's one handshake, then each chat line is its own PSH,ACK packet in either direction with writeUTF's 2-byte length in front, ACKs from TCP, and FIN when someone types bye."

### If something goes wrong

| Problem | Fix |
|---|---|
| `'javac' is not recognized as an internal or external command` (Windows) | The JDK is not on PATH. Use the full path, e.g. `"C:\Program Files\Java\jdk-17\bin\javac" Server.java Client.java` and `"C:\Program Files\Java\jdk-17\bin\java" Server` (check the real folder name in `C:\Program Files\Java`). Or ask the lab assistant. |
| Lab PC has Java 8 | Nothing to change. This code uses no Java 11+ methods, so it compiles on Java 8. |
| `local variables referenced from an inner class must be final or effectively final` | Only on very old Java (7 or below). Change `DataInputStream din = ...` to `final DataInputStream din = ...` in both files. |
| `Connection refused` | Server isn't running. Start `java Server` first. |
| Windows Defender Firewall popup | Click **Allow access**. On Mac: click **Allow** on "accept incoming network connections?". |
| `Address already in use` / `BindException` | An old server is still running. Close its window or press Ctrl+C. If you can't find it, on Windows run `netstat -ano \| findstr 5018`, note the PID (last column), then `taskkill /PID <pid> /F`. On Mac: `lsof -i :5018`, then `kill <pid>`. Or change `5018` in **both** files, recompile, change the filter. |
| `class Server is public, should be declared in a file named Server.java` | File name doesn't match the class name. Rename it (and make sure it isn't `Server.java.txt`). |
| `Could not find or load main class` | Run `javac` first, from inside the folder. Type `java Client`, not `java Client.java`. |
| Can't type / messages only come after you type | `receiver.run()` was used instead of `receiver.start()`. Use the given code. |
| Program hangs after `bye` | `System.exit(0)` is missing in the receiver thread. Press Ctrl+C; use the given code. |
| Compile error near `};` | The semicolon after the anonymous Thread's closing `}` is missing. |
| Wireshark shows nothing | Wrong interface (must be the loopback adapter), filter typo, or capture started too late. |
| No "Adapter for loopback traffic capture" (Windows) | Reinstall Wireshark with Npcap and tick **"Support loopback traffic"**. If not allowed, use two PCs and capture on Wi-Fi/Ethernet. |
| Wireshark "no permission" (Mac) | Install/enable ChmodBPF, then reopen Wireshark. |

### Two PCs (only if the examiner asks for real peer-to-peer)

1. On the server PC run `ipconfig` and note the **IPv4 Address** (e.g. `192.168.1.23`). On Mac: `ifconfig en0`.
2. On the client PC, in `Client.java` change `"127.0.0.1"` to that IP. Compile again.
3. Start the server first. Click **Allow access** on the firewall popup.
4. In Wireshark capture on **Wi-Fi** (or **Ethernet**). Same filter. Now two people chat on two machines.

---

## 3. Important points / likely questions for this practical

- **Why multithreading?** Because **waiting for the keyboard and waiting for the network are both "blocking"**: the program stops on that line until something arrives. With one thread you could only wait for one of them. With **two threads**, one waits for my typing while the other waits for incoming messages.
- **How many threads per program?** **Two: the main thread sends what I type, and the receiver thread prints what arrives.**
- **`start()` vs `run()`?** **`start()` creates a new thread** and that new thread runs `run()`. If you call `run()` directly, **no new thread is made**; it just runs like a normal method and blocks the main thread.
- **Two ways to make a thread?** **Extend the `Thread` class** (what we did, as an anonymous class) **or implement `Runnable`** and pass it to `new Thread(...)`.
- **Is TCP full duplex?** **Yes, data can go both ways at the same time** on one connection. That's why one thread can read while the other writes on the same socket.
- **Why `System.exit(0)`?** To **stop the whole program when the chat ends**. Otherwise the main thread would still be stuck waiting for keyboard input.
- **Can you see threads in Wireshark?** **No. Threads are inside the program.** On the network it's just one normal TCP connection.
- **Why 2 extra bytes in each packet?** **`writeUTF` adds 2 bytes holding the message length**, so the receiver knows where each message ends.
- **How would you support many clients?** **Call `accept()` in a loop and start a new thread for each client.** For a group chat, the server sends every message to all connected clients.
- **Is the chat secure?** **No, it's plain text.** Follow TCP Stream in Wireshark shows the whole chat. Real chat apps encrypt it with TLS.

---

## 4. The idea in plain English

Files: `Server.java`, `Client.java` (port **5018**). TCP skeleton is in
`../00-socket-basics/README.md`.

Design chosen: **one-to-one chat between two peers**, each side running **two threads** (one
sending, one receiving). This is the shortest version that is truly "multithreaded" and lets both
people type at any time. A many-clients group chat is described at the end of section 6 but not
used, because it needs a client list and broadcast and roughly doubles the code.

Try writing a chat with ONE thread. The code would be:

```
loop:
    read a line from keyboard   <- program is stuck here until you press Enter
    send it
    read a message from socket  <- program is stuck here until the friend sends
    print it
```

That's a walkie-talkie: you talk, then you must wait for the friend's reply before you can talk
again. If your friend sends two messages in a row, the second one sits unread until you type
something. Both `nextLine()` and `readUTF()` are **blocking** calls, and one thread can only wait
on one thing at a time.

The fix is to hire a second worker. Each program has:

- **Main thread (the mouth):** waits on the keyboard, sends whatever you type.
- **Receiver thread (the ear):** waits on the socket, prints whatever arrives.

Both wait at the same time, independently. Now it's a phone call: either person can talk whenever
they want.

```
          Laptop A (Server)                          Laptop B (Client)
   +-------------------------------+         +-------------------------------+
   | main thread:                  |         | main thread:                  |
   |   keyboard -> writeUTF  ------+--TCP--->+--> readUTF -> print           |
   |                               |         |   (receiver thread)           |
   | receiver thread:              |         |                               |
   |   print <- readUTF  <---------+<--TCP---+---- writeUTF <- keyboard      |
   +-------------------------------+         +-------------------------------+
         one TCP connection, data flows in both directions at once (full duplex)
```

Ending the chat: whoever types `bye` sends it and closes their socket. The other side's receiver
thread reads "bye", prints "Chat ended." and exits the program. On the side that typed bye, closing
the socket makes its own receiver thread's `readUTF` throw an exception, which also prints
"Chat ended." and exits.

## 5. Theory you need

| Primitive | Where in our code |
|---|---|
| socket + bind + listen | `new ServerSocket(5018)` |
| accept | `ss.accept()` |
| socket + connect | `new Socket("127.0.0.1", 5018)` |
| send | `dout.writeUTF(msg)` (main thread) |
| recv | `din.readUTF()` (receiver thread) |
| close | `s.close()` |

**Thread.** An independent path of execution inside one program. All threads share the same
variables (here they share the socket). In Java you create one by subclassing `Thread`,
overriding `run()`, and calling `start()` (not `run()`; `run()` would just execute in the current
thread).

**Full duplex.** A TCP connection has two independent byte streams, one each way. So one thread
can be reading while another is writing on the same socket at the same time with no locking
needed.

**Blocking call.** A method that doesn't return until its event happens: `accept()`, `readUTF()`,
`Scanner.nextLine()`. Threads exist precisely so that one blocked call doesn't freeze everything.

**Multithreading here vs a multithreaded server.** "Multithreaded" can mean either (a) each peer
uses separate send and receive threads (our design), or (b) the server creates a new thread per
client so many clients can connect at once. (b) is a group chat; we explain it below.

## Pseudocode

**Server**

```cpp
auto client = acceptTcp(listenTcp(5018));
startThread([&] {
    while (auto msg = readTextOrEof(client)) {
        print(msg); if (msg == "bye") break;
    }
    endChat();
});
while (auto line = readLineOrEof()) {
    sendText(client, line);
    if (line == "bye") break;
}
endChat();
```

**Client**

```cpp
auto server = connectTcp(serverIp, 5018);
startThread([&] {
    while (auto msg = readTextOrEof(server)) {
        print(msg); if (msg == "bye") break;
    }
    endChat();
});
while (auto line = readLineOrEof()) {
    sendText(server, line);
    if (line == "bye") break;
}
endChat();
```

## 6. Solution

### Server.java

```java
import java.io.*;
import java.net.*;
import java.util.Scanner;

public class Server {
    public static void main(String[] args) throws Exception {
        ServerSocket ss = new ServerSocket(5018);
        System.out.println("Chat server waiting on port 5018...");
        Socket s = ss.accept();
        System.out.println("Client connected. Start typing (bye to quit).");

        DataInputStream din = new DataInputStream(s.getInputStream());
        DataOutputStream dout = new DataOutputStream(s.getOutputStream());

        // Thread 2: keeps RECEIVING messages in the background
        Thread receiver = new Thread() {
            public void run() {
                try {
                    while (true) {
                        String msg = din.readUTF();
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
            dout.writeUTF(msg);
            dout.flush();
            if (msg.equals("bye")) break;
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
        Socket s = new Socket("127.0.0.1", 5018);
        System.out.println("Connected to chat server. Start typing (bye to quit).");

        DataInputStream din = new DataInputStream(s.getInputStream());
        DataOutputStream dout = new DataOutputStream(s.getOutputStream());

        // Thread 2: keeps RECEIVING messages in the background
        Thread receiver = new Thread() {
            public void run() {
                try {
                    while (true) {
                        String msg = din.readUTF();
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
            dout.writeUTF(msg);
            dout.flush();
            if (msg.equals("bye")) break;
        }
        s.close();
    }
}
```

The two files are identical except for the connect part (`ServerSocket`+`accept` vs `Socket`)
and the label printed ("Client:" vs "Server:"). Write one, copy it, change those lines.

### Walkthrough, block by block

1. **Connection:** standard TCP skeleton, port 5018.
2. **Receiver thread:** `new Thread() { public void run() { ... } }` is an anonymous class: a
   Thread subclass written inline so we don't need a separate class file. Inside `run()`, an
   endless `readUTF()` loop prints every incoming message. It can use `din` because `din` is never
   reassigned (Java calls this "effectively final").
3. **`receiver.start()`:** from this line on, two threads run in parallel.
4. **Main thread loop:** wait for a typed line, send it, flush. If it was `bye`, leave the loop
   and close the socket.
5. **Ending:** the receiver loop ends either because the peer sent "bye" or because the socket
   was closed (exception, caught by the empty catch). Either way it prints "Chat ended." and
   `System.exit(0)` stops the whole program, including the main thread that may still be waiting
   on the keyboard.

### If the examiner wants many clients (group chat), the idea

```
server:
    while (true) {
        Socket s = ss.accept();              // accept in a loop
        add s's output stream to a list
        start a new Thread for s:  readUTF in a loop, write each message to every stream in the list
    }
client: exactly the same Client.java as above
```

One thread per client on the server is the classic "multithreaded server". We did not use it
because it needs a shared list and broadcasting, and the aim is satisfied by the two-peer version.

## 7. How to run

Terminal 1:
```
cd 18-tcp-multithreaded-chat
javac Server.java Client.java
java Server
```

Terminal 2:
```
java Client
```

Type in either terminal at any time. Type `bye` to end.

Real output from a test run. Input was piped with delays to simulate typing; in a real terminal
your own typed lines also appear in your window.
Server "typed": `Hi client, server here`, `I can send two in a row`, `ok see you`.
Client "typed": `Hello server!`, `Typing while you type`, `bye`.

Client terminal:
```
Connected to chat server. Start typing (bye to quit).
Server: Hi client, server here
Server: I can send two in a row
Server: ok see you
Chat ended.
```

Server terminal:
```
Chat server waiting on port 5018...
Client connected. Start typing (bye to quit).
Client: Hello server!
Client: Typing while you type
Client: bye
Chat ended.
```

Notice the server sent two messages in a row without waiting for the client: that is only
possible because of the separate receiver thread.

### Peer to peer across two laptops

Same Wi-Fi/hotspot. Server laptop: `ifconfig en0 | grep "inet "` (e.g. `192.168.1.7`). In
Client.java replace `"127.0.0.1"` with that IP, recompile. Start the server first, click Allow on
the macOS firewall prompt, then run the client. Now two people chat across two machines.

## 8. Wireshark demo

1. Interface **Loopback: lo0** (one laptop) or **Wi-Fi: en0** (two laptops). Start capture.
2. Chat a few lines in both directions, then `bye`. Stop capture.
3. Filter: `tcp.port == 5018`

What to point at:

```
[SYN] [SYN,ACK] [ACK]                 handshake, once
[PSH,ACK] client -> 5018  Len=15      "Hello server!" (2 + 13)
[ACK]     5018 -> client
[PSH,ACK] 5018 -> client  Len=24      "Hi client, server here" (2 + 22)
[ACK]     client -> 5018
[PSH,ACK] 5018 -> client              "I can send two in a row"   <- two in a row from
[PSH,ACK] 5018 -> client              "ok see you"                   the same side
...
[PSH,ACK] client -> 5018  Len=5       "bye"
[FIN,ACK] ... [FIN,ACK] ... [ACK]     teardown
```

- Every chat line is one PSH,ACK segment; its payload in the hex pane is `00 len` + the text.
- Point out messages flowing **both ways on the same connection** (same port pair): full duplex.
- Show the timestamps: messages from each side come at arbitrary times, not strictly alternating.
- **Follow > TCP Stream** shows the whole chat, each side in a different colour. The chat is
  plain text: anyone sniffing the Wi-Fi can read it (this is why real chat apps use TLS).
- Threads are **not visible** in Wireshark: threading is inside the program. On the wire it is a
  normal TCP connection. Good point to make if asked "where are the threads in the capture?".

Fiddler only sees HTTP/HTTPS, so it cannot capture this raw TCP chat; Wireshark can.

## 9. Viva questions

1. **Why do we need multithreading in a chat?** Because **reading the keyboard and reading the socket are both blocking calls**: the program stops on that line until data comes. With one thread you'd have to take turns, like a walkie-talkie. **Two threads let us wait for both at the same time**, so anyone can type any time.
2. **How many threads per program?** **Two: the main thread sends, the receiver thread receives.**
3. **What is a thread?** A thread is **a separate line of work running inside the same program**, at the same time as others. All threads of a program share the same memory.
4. **Difference between `start()` and `run()`?** **`start()` creates a new thread**, and that thread then calls `run()`. Calling **`run()` directly creates no new thread**; it just runs like a normal method in the current thread.
5. **Two ways to create a thread in Java?** **Extend `Thread` and override `run()`, or implement `Runnable`** and pass it to `new Thread(r)`. We used the first way, as an anonymous class.
6. **Is TCP full duplex?** **Yes, both sides can send at the same time** on one connection. That's why one thread can read while the other writes.
7. **Why `System.exit(0)` in the receiver?** To **end the whole program when the chat ends**. Otherwise the main thread would stay stuck in `nextLine()`, waiting for you to type.
8. **What happens when one side types bye?** That side **sends "bye" and closes its socket**. The other side receives "bye", prints "Chat ended." and exits. In Wireshark you see the **FIN packets** that close the connection.
9. **Can threads be seen in Wireshark?** **No. Threads exist only inside the program**; on the network it's just one TCP connection.
10. **How would you support many clients?** **The server calls `accept()` in a loop and starts a new thread for each client.** To send a message to everyone, it keeps a list of all clients' output streams and writes the message to each one.
11. **What is a race condition, and do we have one?** A race condition is when **two threads change the same data at the same time and the result depends on who goes first**. We **don't have one**: one thread only reads and the other only writes, on separate streams, and they share no variable. At most, printed lines on the screen may mix a little.
12. **What is a daemon thread?** A **background thread that doesn't keep the program alive**; Java exits when only daemon threads are left. We didn't need it because we call `System.exit(0)`.
13. **What does `accept()` return?** It returns **a new Socket used only for talking to that one client**.
14. **Why TCP for chat?** Because **chat messages must not be lost or arrive in the wrong order**, and TCP guarantees both.
15. **Why is the payload 2 bytes more than the message length?** Because **`writeUTF` adds a 2-byte length in front** of the message.
16. **Is this chat secure?** **No, it's plain text**; Follow TCP Stream in Wireshark shows the whole chat. Real apps encrypt messages with TLS.

## C++ implementation

Use [`Server.cpp`](Server.cpp) and [`Client.cpp`](Client.cpp). Keep the shared [Socket.h](../Socket.h) in the parent folder. See [C++ socket basics](../00-socket-basics/README.md#c-implementation) for `bind`, `listen`, `accept` and `connect`.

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

Send a line in each direction, then type `bye` on either side. Each message gets its own line on the receiving terminal.

If the Windows server reports `bind failed (socket error 10048)`, check whether TCP port 5018 is already in use. If you change the port, use the same one in both programs.

### Walkthrough

A `thread` blocks in `readUTF` so the main thread can use `readLine` and `writeUTF`. When either side types or receives `bye`, the process ends, including any thread waiting on keyboard input.

### C++ viva questions

**What would happen if both reads were in the main loop?**

A blocking keyboard read would stop that loop from receiving network messages until the user types something.
