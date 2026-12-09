#include "../Socket.h"

#include <iostream>

using namespace std;

constexpr int PORT = 5050;

// Same mod-2 division as the sender.
string divide(string r, const string& gen) {
    for (size_t i = 0; i + gen.size() <= r.size(); i++) {
        if (r[i] == '1') {
            for (size_t j = 0; j < gen.size(); j++) {
                r[i + j] = (r[i + j] == gen[j]) ? '0' : '1';
            }
        }
    }
    return r.substr(r.size() - (gen.size() - 1));
}

int main() try {
    Socket server = listenTcp(PORT);
    cout << "Waiting for sender on port " << PORT << "..." << endl;
    Socket socket = acceptTcp(server);

    string gen = readUTF(socket);
    if (gen.empty()) throw runtime_error("Expected a CRC generator");
    while (true) {
        string code = readUTF(socket);
        string rem = divide(code, gen);
        cout << "Received " << code << "  remainder = " << rem << '\n';

        if (rem.find('1') != string::npos) {
            cout << "Error detected -> sending NAK (please resend)" << endl;
            writeUTF(socket, "NAK");
        } else {
            string data = code.substr(0, code.size() - (gen.size() - 1));
            cout << "No error. Data = " << data << " -> sending ACK" << endl;
            writeUTF(socket, "ACK");
            break;
        }
    }
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
