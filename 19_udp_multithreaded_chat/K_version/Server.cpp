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
    bindSocket(ds, 5019);
    cout << "UDP chat server on port 5019, waiting for client..." << endl;

    // First packet tells us WHO the client is (its IP and port).
    char buf[1024];
    sockaddr_in peer{};
    int n = receiveDatagram(ds, buf, sizeof(buf), &peer);
    cout << "Client: " << string(buf, n) << endl;

    // Thread 2: keeps RECEIVING messages in the background.
    thread receiver([&] {
        try {
            char buf[1024];
            while (true) {
                int n = receiveDatagram(ds, buf, sizeof(buf));
                string msg(buf, n);
                cout << ("Client: " + msg + '\n') << flush;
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
