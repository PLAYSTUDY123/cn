#include "../Socket.h"

#include <array>
#include <iostream>

using namespace std;

constexpr int PORT = 5003;
constexpr int MAX_FRAMES = 100;

int main() try {
    Socket ss = listenTcp(PORT);
    cout << "Waiting for sender on port " << PORT << "..." << endl;
    Socket s = acceptTcp(ss);
    cout << "Sender connected.\n";

    array<bool, MAX_FRAMES> buffer{};   // buffer[k] = frame k is here
    int expected = 0;                        // next frame to deliver in order
    bool nakSent = false;

    while (true) {
        string msg = readUTF(s);        // e.g. "FRAME 3"
        if (msg == "END") break;

        int k = stoi(msg.substr(6));
        buffer.at(k) = true;
        writeUTF(s, "ACK " + to_string(k));  // individual ACK

        if (k == expected) {
            cout << "Received frame " << k << ", sent ACK " << k << '\n';
            while (expected < MAX_FRAMES && buffer[expected]) {
                cout << "  Delivered frame " << expected << '\n';
                expected++;
            }
            nakSent = false;
        } else {
            cout << "Received frame " << k << " out of order -> BUFFERED, sent ACK " << k << '\n';
            if (!nakSent) {
                writeUTF(s, "NAK " + to_string(expected));
                cout << "  Frame " << expected << " missing -> sent NAK " << expected << '\n';
                nakSent = true;
            }
        }
        cout << flush;
    }

    cout << "Transfer complete.\n";
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
