#include "../Socket.h"

#include <filesystem>
#include <fstream>
#include <iostream>

using namespace std;

int main() try {
    Socket ds = openSocket(SOCK_DGRAM);
    bindSocket(ds, 5013);                     // UDP has no listen/accept
    cout << "UDP server waiting on port 5013..." << endl;
    char buf[1024];

    while (true) {
        int n = receiveDatagram(ds, buf, sizeof(buf));
        string name(buf, n);            // packet 1: file name
        if (name == "exit") break;

        n = receiveDatagram(ds, buf, sizeof(buf));
        long long size = stoll(string(buf, n));  // packet 2: file size

        auto fileName = filesystem::u8path(name);
        if (fileName != fileName.filename()) throw runtime_error("Expected a file name");
        ofstream file(filesystem::u8path("received_" + name), ios::binary);
        if (!file) throw runtime_error("Could not open received_" + name);
        long long got = 0;
        while (true) {                       // packets 3..n: data, until "END"
            n = receiveDatagram(ds, buf, sizeof(buf));
            if (string(buf, n) == "END") break;
            if (!file.write(buf, n)) throw runtime_error("Could not save received_" + name);
            got += n;
        }
        file.close();
        if (!file) throw runtime_error("Could not save received_" + name);

        cout << "Received " << name << ": " << got << " of " << size << " bytes"
                  << (got == size ? " (complete)" : " (SOME PACKETS LOST)") << endl;
    }
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
