#include "../Socket.h"

#include <charconv>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

// Java split(" ") keeps empty fields between spaces and drops trailing ones.
vector<string> split(const string& msg) {
    vector<string> parts;
    istringstream input(msg);
    string part;
    while (getline(input, part, ' ')) parts.push_back(part);
    while (!parts.empty() && parts.back().empty()) parts.pop_back();
    return parts;
}

double number(const string& text) {
    size_t first = text.find_first_not_of(" \t\r\n\f\v");
    if (first == string::npos) throw invalid_argument("Invalid number");
    string token = text.substr(first, text.find_last_not_of(" \t\r\n\f\v") - first + 1);
    size_t sign = (token[0] == '+' || token[0] == '-') ? 1 : 0;
    string magnitude = token.substr(sign);
    if (magnitude == "Infinity" || magnitude == "NaN") return strtod(token.c_str(), nullptr);

    // Java also accepts an optional f/F/d/D suffix and requires p for hex floats.
    if (token.find_first_of("fFdD", token.size() - 1) != string::npos) token.pop_back();
    if (token.size() == sign || token.find_first_of("0123456789.", sign) != sign
        || (token[sign] == '0' && token.find_first_of("xX", sign + 1) == sign + 1
            && token.find_first_of("pP") == string::npos)) {
        throw invalid_argument("Invalid number");
    }
    char* end;
    double value = strtod(token.c_str(), &end);
    if (end == token.c_str() || end != token.c_str() + token.size()) {
        throw invalid_argument("Invalid number");
    }
    return value;
}

// Java formats the decimal value to four places, rounding a halfway digit up.
string formatResult(double value) {
    if (isnan(value)) return "NaN";
    if (isinf(value)) return value < 0 ? "-Infinity" : "Infinity";

    char buffer[32];
    auto converted = to_chars(buffer, buffer + sizeof(buffer), abs(value), chars_format::scientific);
    if (converted.ec != errc{}) throw runtime_error("Could not format result");
    string scientific(buffer, converted.ptr);
    size_t exponent = scientific.find('e');
    int point = 1 + stoi(scientific.substr(exponent + 1));
    string digits = scientific.substr(0, exponent);
    digits.erase(1, 1);                    // remove the decimal point from the mantissa
    if (point < 1) {
        digits.insert(0, 1 - point, '0');
        point = 1;
    }

    int keep = point + 4;
    bool roundUp = digits.size() > static_cast<size_t>(keep) && digits[keep] >= '5';
    digits.resize(keep, '0');
    if (roundUp) {
        int i = keep - 1;
        while (i >= 0 && digits[i] == '9') digits[i--] = '0';
        if (i >= 0) {
            digits[i]++;
        } else {
            digits.insert(0, 1, '1');
            point++;
        }
    }
    digits.insert(point, 1, '.');
    return signbit(value) ? "-" + digits : digits;
}

int main() try {
    Socket ss = listenTcp(5011);
    cout << "Calculator server waiting on port 5011..." << endl;
    sockaddr_in peer{};
    Socket s = acceptTcp(ss, &peer);
    cout << "Client connected: /" << ipAddress(peer) << '\n';

    while (true) {
        string msg = readUTF(s);        // e.g. "10 + 5" or "sin 30"
        if (msg == "exit") break;
        cout << "Client asked: " << msg << endl;

        vector<string> p = split(msg);
        string reply;
        try {
            double ans;
            if (p.size() == 3) {           // arithmetic: a op b
                double a = number(p[0]);
                double b = number(p[2]);
                if (p[1] == "+") ans = a + b;
                else if (p[1] == "-") ans = a - b;
                else if (p[1] == "*") ans = a * b;
                else if (p[1] == "/") ans = a / b;
                else throw invalid_argument("Invalid operator");
            } else {                       // trigonometry: fn angle
                double r = number(p.at(1)) * (acos(-1.0) / 180.0);
                if (p[0] == "sin") ans = sin(r);
                else if (p[0] == "cos") ans = cos(r);
                else if (p[0] == "tan") ans = tan(r);
                else throw invalid_argument("Invalid function");
            }
            reply = "Result = " + formatResult(ans);
        } catch (const exception&) {
            reply = "Invalid input. Use: 10 + 5  or  sin 30";
        }
        writeUTF(s, reply);
    }

    cout << "Client said exit. Closing.\n";
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
