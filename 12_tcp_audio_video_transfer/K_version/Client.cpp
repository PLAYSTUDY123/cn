#include "../Socket.h"

#include <filesystem>
#include <fstream>
#include <iostream>

using namespace std;

int main() try {
    Socket s = connectTcp("127.0.0.1", 5012);
    cout << "Connected to server\n";

    while (true) {
        cout << "Enter file path (or exit): ";
        string path;
        if (!readLine(cin, path) || path == "exit") {
            writeUTF(s, "exit");
            break;
        }

        auto filePath = filesystem::u8path(path);
        ifstream file(filePath, ios::binary);
        if (!file) throw runtime_error("Could not open " + path);
        string name = filePath.filename().u8string();
        uint64_t size = filesystem::file_size(filePath);
        writeUTF(s, name);                   // 1. file name
        writeLong(s, size);                  // 2. file size

        char buf[4096];
        uint64_t left = size;
        while (left > 0) {                    // 3. the bytes, 4 KB at a time
            int n = static_cast<int>(min<uint64_t>(sizeof(buf), left));
            if (!file.read(buf, n)) throw runtime_error("Could not read " + path);
            sendAll(s, buf, n);
            left -= n;
        }

        cout << "Sent " << name << " (" << size << " bytes)\n";
        cout << "Server: " << readUTF(s) << '\n';
    }
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
