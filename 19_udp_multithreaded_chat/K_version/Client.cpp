#include "../Socket.h"

#include <cstdlib>
#include <iostream>
#include <thread>

using namespace std;

[[noreturn]] void endChat(int status = 0) {
    cout << "Chat ended." << endl;
    // Exit both threads, including one that may be blocked on keyboard input.
    _Exit(status);
}

int main() try {
    Socket ds = openSocket(SOCK_DGRAM);
    sockaddr_in peer = ipv4Address("127.0.0.1", 5019);

    // Say hello first, so the server learns our IP and port.
    sendDatagram(ds, peer, "joined the chat");
    cout << "Joined. Start typing (bye to quit)." << endl;

    // Thread 2: keeps RECEIVING messages in the background.
    thread receiver([&] {
        try {
            char buf[1024];
            while (true) {
                int n = receiveDatagram(ds, buf, sizeof(buf));
                string msg(buf, n);
                cout << ("Server: " + msg + '\n') << flush;
                if (msg == "bye") break;
            }
        } catch (const exception&) {
            // A closed peer also ends the chat.
        }
        endChat();
    });

    // Thread 1 (main): keeps SENDING what we type.
    try {
        string msg;
        while (readLine(cin, msg)) {
            sendDatagram(ds, peer, msg);
            if (msg == "bye") break;
        }
    } catch (const exception& e) {
        cerr << e.what() << endl;
        endChat(1);
    }
    endChat();
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
