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
    Socket ss = listenTcp(5018);
    cout << "Chat server waiting on port 5018..." << endl;
    Socket s = acceptTcp(ss);
    cout << "Client connected. Start typing (bye to quit)." << endl;

    // Thread 2: keeps RECEIVING messages in the background.
    thread receiver([&] {
        try {
            while (true) {
                string msg = readUTF(s);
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
            writeUTF(s, msg);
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
