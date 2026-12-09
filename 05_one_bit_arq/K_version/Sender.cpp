#include "../Socket.h"

#include <iostream>

using namespace std;

constexpr int PORT = 5001;

int main() try {
    int n, lost;
    cout << "Enter number of frames: ";
    if (!(cin >> n)) return 1;
    cout << "Which frame should be lost? (-1 for none): ";
    if (!(cin >> lost)) return 1;

    Socket s = connectTcp("127.0.0.1", PORT);
    setReceiveTimeout(s, 2000);              // wait 2 s for an ACK

    int i = 0;
    while (i < n) {
        int seq = i % 2;                     // one bit: 0, 1, 0, 1 ...

        if (i == lost) {
            cout << "Frame " << i << " (seq " << seq << ") LOST" << endl;
            lost = -1;                      // lose it only once
        } else {
            writeUTF(s, "FRAME " + to_string(i) + " SEQ " + to_string(seq));
            cout << "Sent frame " << i << " (seq " << seq << ")" << endl;
        }

        try {
            string ack = readUTF(s);
            cout << "Received " << ack << '\n';
            i++;                            // ACK came, go to next frame
        } catch (const SocketTimeout&) {
            cout << "TIMEOUT! Resending frame " << i << '\n';
        }
    }

    writeUTF(s, "END");
    cout << "All frames sent.\n";
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
