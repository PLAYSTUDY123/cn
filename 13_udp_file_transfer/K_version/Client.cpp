#include "../Socket.h"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <thread>

using namespace std;

int main() try {
    Socket ds = openSocket(SOCK_DGRAM);       // any free port is fine for the client
    sockaddr_in peer = ipv4Address("127.0.0.1", 5013);

    while (true) {
        cout << "Enter file path (or exit): ";
        string path;
        if (!readLine(cin, path) || path == "exit") {
            sendDatagram(ds, peer, "exit");
            break;
        }

        auto filePath = filesystem::u8path(path);
        ifstream file(filePath, ios::binary);
        if (!file) throw runtime_error("Could not open " + path);
        string name = filePath.filename().u8string();

        sendDatagram(ds, peer, name);        // packet 1: name
        sendDatagram(ds, peer, to_string(filesystem::file_size(filePath)));  // packet 2: size

        char buf[1024];
        int count = 0;
        while (file.read(buf, sizeof(buf)) || file.gcount() > 0) {
            sendDatagram(ds, peer, buf, static_cast<int>(file.gcount()));  // packets 3..n
            count++;
            this_thread::sleep_for(chrono::milliseconds(1));
        }
        if (file.bad()) throw runtime_error("Could not read " + path);

        sendDatagram(ds, peer, "END");       // last packet: END marker
        cout << "Sent " << name << " in " << count << " packets\n";
    }
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
