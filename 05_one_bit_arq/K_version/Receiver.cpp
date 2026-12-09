#include "../Socket.h"

#include <iostream>
#include <sstream>

using namespace std;

constexpr int PORT = 5001;

int main() try {
    cout << "Which frame's ACK should be lost? (-1 for none): ";
    int lostAck;
    if (!(cin >> lostAck)) return 1;

    Socket ss = listenTcp(PORT);
    cout << "Waiting for sender on port " << PORT << "..." << endl;
    Socket s = acceptTcp(ss);
    cout << "Sender connected.\n";

    int expected = 0;                        // next expected seq number (0 or 1)
    while (true) {
        string msg = readUTF(s);        // e.g. "FRAME 3 SEQ 1"
        if (msg == "END") break;

        istringstream parts(msg);
        string label, seqLabel;
        int frame, seq;
        if (!(parts >> label >> frame >> seqLabel >> seq)) {
            throw runtime_error("Expected FRAME number SEQ number");
        }

        if (seq == expected) {
            cout << "Received frame " << frame << " (seq " << seq << ") -> accepted\n";
            expected = 1 - expected;
        } else {
            cout << "Duplicate frame " << frame << " (seq " << seq << ") -> discarded\n";
        }

        if (frame == lostAck) {
            cout << "ACK " << seq << " LOST" << endl;
            lostAck = -1;                    // lose it only once
        } else {
            writeUTF(s, "ACK " + to_string(seq));
            cout << "Sent ACK " << seq << endl;
        }
    }

    cout << "Transfer complete.\n";
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
