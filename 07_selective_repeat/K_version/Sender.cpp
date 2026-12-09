#include "../Socket.h"

#include <iostream>
#include <vector>

using namespace std;

constexpr int PORT = 5003;

int main() try {
    int n, w, lost;
    cout << "Enter number of frames: ";
    if (!(cin >> n) || n < 0 || n > 100) {
        throw runtime_error("Enter a frame count between 0 and 100");
    }
    cout << "Enter window size: ";
    if (!(cin >> w) || w < 1) throw runtime_error("Window size must be positive");
    cout << "Which frame should be lost? (-1 for none): ";
    if (!(cin >> lost)) return 1;

    Socket s = connectTcp("127.0.0.1", PORT);
    setReceiveTimeout(s, 2000);

    vector<bool> acked(n);              // which frames are ACKed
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

        // 2) Wait for an ACK or NAK.
        try {
            string msg = readUTF(s);
            int k = stoi(msg.substr(4));
            if (msg.substr(0, 3) == "ACK") {
                acked.at(k) = true;
                cout << "Received ACK " << k << '\n';
            } else {
                cout << "Received NAK " << k << " -> resending ONLY frame " << k << '\n';
                writeUTF(s, "FRAME " + to_string(k));
            }
        } catch (const SocketTimeout&) {
            for (int i = base; i < next; i++) {
                if (!acked[i]) {
                    cout << "TIMEOUT for frame " << i << " -> resending ONLY frame " << i << '\n';
                    writeUTF(s, "FRAME " + to_string(i));
                }
            }
        }

        // 3) Slide the window past every ACKed frame.
        while (base < n && acked[base]) base++;
    }

    writeUTF(s, "END");
    cout << "All frames sent.\n";
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
