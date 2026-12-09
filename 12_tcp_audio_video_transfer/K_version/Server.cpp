#include "../Socket.h"

#include <filesystem>
#include <fstream>
#include <iostream>

using namespace std;

int main() try {
    Socket ss = listenTcp(5012);
    cout << "Server waiting on port 5012..." << endl;
    sockaddr_in peer{};
    Socket s = acceptTcp(ss, &peer);
    cout << "Client connected: /" << ipAddress(peer) << '\n';

    while (true) {
        string name = readUTF(s);        // 1. file name
        if (name == "exit") break;
        uint64_t size = readLong(s);     // 2. file size

        auto fileName = filesystem::u8path(name);
        if (fileName != fileName.filename()) throw runtime_error("Expected a file name");
        ofstream file(filesystem::u8path("received_" + name), ios::binary);
        if (!file) throw runtime_error("Could not open received_" + name);
        char buf[4096];
        uint64_t left = size;
        while (left > 0) {                    // 3. read exactly 'size' bytes
            int n = static_cast<int>(min<uint64_t>(sizeof(buf), left));
            readExact(s, buf, n);
            if (!file.write(buf, n)) throw runtime_error("Could not save received_" + name);
            left -= n;
        }
        file.close();
        if (!file) throw runtime_error("Could not save received_" + name);

        cout << "Received " << name << " (" << size << " bytes) -> received_" << name << endl;
        writeUTF(s, "OK, got " + to_string(size) + " bytes");
    }
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
