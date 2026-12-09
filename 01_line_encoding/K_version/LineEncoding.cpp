#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

string sym(int v) {
    return v == 1 ? "+V" : (v == 0 ? "0" : "-V");
}

// Print the level list and a 3-row ASCII waveform (+V, 0, -V).
void show(const string& name, const string& bits, const vector<int>& lv) {
    cout << '\n' << name << '\n';

    // 1) Level of each bit, e.g. +V or +V/-V when it changes in the middle.
    cout << "Levels :";
    for (size_t i = 0; i < bits.size(); i++) {
        string s = sym(lv[2 * i]);
        if (lv[2 * i + 1] != lv[2 * i]) s += "/" + sym(lv[2 * i + 1]);
        cout << ' ' << s;
    }
    cout << '\n';

    // 2) Waveform: bits on top, then one row per voltage level.
    cout << "Bits   ";
    for (char bit : bits) cout << "   " << bit << "  ";
    cout << '\n';

    const char* label[] = {"+V     ", "0      ", "-V     "};
    for (int r = 0; r < 3; r++) {
        int row = 1 - r;                     // +1, 0, -1
        cout << label[r];
        for (size_t k = 0; k < lv.size(); k++) {
            int prev = (k == 0) ? lv[0] : lv[k - 1];
            bool edge = prev != lv[k] && row <= max(prev, lv[k])
                                      && row >= min(prev, lv[k]);
            cout << (edge ? '|' : ' ');
            cout << (lv[k] == row ? "__" : "  ");
        }
        cout << '\n';
    }
}

int main() {
    cout << "Enter bit string: ";
    string bits;
    if (!(cin >> bits)) return 1;
    size_t n = bits.size();

    // Every bit is split into 2 halves, so each scheme has 2n levels.
    // A level is +1 (+V), 0 (0V) or -1 (-V).
    vector<int> uni(2 * n), polar(2 * n), rz(2 * n), nrzi(2 * n);
    vector<int> ami(2 * n), man(2 * n), dman(2 * n);

    int nrziLevel = -1;                      // line starts LOW
    int lastOne = -1;                        // the first 1 becomes +V
    int dmanEnd = -1;                        // line was LOW before the first bit

    for (size_t i = 0; i < n; i++) {
        size_t h1 = 2 * i, h2 = 2 * i + 1;
        bool one = bits[i] == '1';

        // Unipolar NRZ: 1 = +V, 0 = 0V.
        uni[h1] = uni[h2] = one ? 1 : 0;

        // Polar NRZ-L: 1 = +V, 0 = -V.
        polar[h1] = polar[h2] = one ? 1 : -1;

        // Polar RZ: 1 = +V, 0 = -V for the first half, then return to 0V.
        rz[h1] = one ? 1 : -1;
        rz[h2] = 0;

        // NRZ-I: 1 = invert the level, 0 = keep the level.
        if (one) nrziLevel = -nrziLevel;
        nrzi[h1] = nrzi[h2] = nrziLevel;

        // Bipolar AMI: 0 = 0V, 1 = +V and -V alternately.
        if (one) {
            lastOne = -lastOne;
            ami[h1] = ami[h2] = lastOne;
        }

        // Manchester (IEEE 802.3): 0 = high->low, 1 = low->high.
        man[h1] = one ? -1 : 1;
        man[h2] = -man[h1];

        // Diff Manchester: 0 = transition at start, 1 = no transition at start.
        // There is always a transition in the middle.
        dman[h1] = one ? dmanEnd : -dmanEnd;
        dman[h2] = -dman[h1];
        dmanEnd = dman[h2];
    }

    show("Unipolar NRZ", bits, uni);
    show("Polar NRZ-L", bits, polar);
    show("Polar RZ", bits, rz);
    show("NRZ-I", bits, nrzi);
    show("Bipolar AMI", bits, ami);
    show("Manchester", bits, man);
    show("Differential Manchester", bits, dman);
}
