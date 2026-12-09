#include "../Socket.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>

using namespace std;

int main() try {
    Socket s = connectTcp("127.0.0.1", 5010);
    cout << "Connected to server\n";

    // Part 1: say hello to each other.
    writeUTF(s, "Hello from Client!");
    cout << "Server says: " << readUTF(s) << '\n';

    // Part 2: send a text file (name, then content).
    cout << "Enter file path: ";
    string path;
    if (!readLine(cin, path)) return 1;
    auto filePath = filesystem::u8path(path);
    ifstream file(filePath, ios::binary);
    if (!file) throw runtime_error("Could not open " + path);
    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    writeUTF(s, filePath.filename().u8string());
    writeUTF(s, content);
    cout << "Server says: " << readUTF(s) << '\n';
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
