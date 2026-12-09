#include "../Socket.h"

#include <filesystem>
#include <fstream>
#include <iostream>

using namespace std;

int main() try {
    Socket ss = listenTcp(5010);
    cout << "Server waiting on port 5010..." << endl;
    sockaddr_in peer{};
    Socket s = acceptTcp(ss, &peer);
    cout << "Client connected: /" << ipAddress(peer) << '\n';

    // Part 1: say hello to each other.
    cout << "Client says: " << readUTF(s) << '\n';
    writeUTF(s, "Hello from Server!");

    // Part 2: receive a text file (name, then content).
    string name = readUTF(s);
    string content = readUTF(s);
    auto fileName = filesystem::u8path(name);
    if (fileName != fileName.filename()) throw runtime_error("Expected a file name");
    ofstream file(filesystem::u8path("received_" + name), ios::binary);
    file.write(content.data(), content.size());
    file.close();
    if (!file) throw runtime_error("Could not save received_" + name);

    cout << "Saved file as received_" << name << '\n';
    writeUTF(s, "File " + name + " received");
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
