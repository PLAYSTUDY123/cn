#include "../Socket.h"

#include <iostream>

using namespace std;

constexpr int PORT = 5002;

int main() try {
    Socket ss = listenTcp(PORT);
    cout << "Waiting for sender on port " << PORT << "..." << endl;
    Socket s = acceptTcp(ss);
    cout << "Sender connected.\n";

    int expected = 0;                        // receiver window size = 1
    while (true) {
        string msg = readUTF(s);        // e.g. "FRAME 3"
        if (msg == "END") break;

        int frame = stoi(msg.substr(6));
        if (frame == expected) {
            cout << "Received frame " << frame << " -> accepted, sent ACK " << frame << '\n';
            writeUTF(s, "ACK " + to_string(frame));
            expected++;
        } else {
            cout << "Received frame " << frame << " -> out of order (expected "
                      << expected << "), discarded\n";
        }
        cout << flush;
    }

    cout << "Transfer complete.\n";
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
