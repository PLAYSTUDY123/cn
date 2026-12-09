#include "../Socket.h"

#include <iostream>

using namespace std;

int main() try {
    Socket s = connectTcp("127.0.0.1", 5011);
    cout << "Connected. Type like: 10 + 5   or   sin 30   (exit to quit)\n";

    while (true) {
        cout << "> ";
        string msg;
        if (!readLine(cin, msg)) break;
        writeUTF(s, msg);
        if (msg == "exit") break;
        cout << readUTF(s) << '\n';
    }
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
