#include "../Socket.h"

#include <iostream>

using namespace std;

constexpr int PORT = 5002;

int main() try {
    int n, w, lost;
    cout << "Enter number of frames: ";
    if (!(cin >> n)) return 1;
    cout << "Enter window size: ";
    if (!(cin >> w) || w < 1) throw runtime_error("Window size must be positive");
    cout << "Which frame should be lost? (-1 for none): ";
    if (!(cin >> lost)) return 1;

    Socket s = connectTcp("127.0.0.1", PORT);
    setReceiveTimeout(s, 2000);              // timer for the oldest frame

    int base = 0;                           // oldest frame not yet ACKed
    int next = 0;                           // next new frame to send

    while (base < n) {
        // 1) Send every frame the window allows.
        while (next - base < w && next < n) {
            if (next == lost) {
                cout << "Frame " << next << " LOST" << endl;
                lost = -1;
            } else {
                writeUTF(s, "FRAME " + to_string(next));
                cout << "Sent frame " << next << endl;
            }
            next++;
        }

        // 2) Wait for an ACK.
        try {
            string msg = readUTF(s);
            int ack = stoi(msg.substr(4));
            base = ack + 1;                 // cumulative: everything up to ack is done
            cout << "Received ACK " << ack << " -> window slides, base = " << base << '\n';
        } catch (const SocketTimeout&) {
            cout << "TIMEOUT for frame " << base
                      << " -> go back, resend from frame " << base << '\n';
            next = base;
        }
    }

    writeUTF(s, "END");
    cout << "All frames sent.\n";
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
