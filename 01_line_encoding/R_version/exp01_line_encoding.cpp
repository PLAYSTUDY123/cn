// Experiment 1: Line Encoding Schemes with ASCII Waveform Graphs
// Unipolar NRZ, Polar NRZ-L, Polar NRZ-I, Bipolar AMI, Manchester, Differential Manchester
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

void drawWave(const string& title, const string& bits, const vector<int>& levels) {
    cout << "\n--- " << title << " ---\n";
    cout << "Bits:  ";
    for (size_t i = 0; i < bits.size(); i++)
        cout << "   " << bits[i] << "    ";
    cout << "\n";

    int rows[3] = {1, 0, -1};
    const char* labels[3] = {"+1 | ", " 0 | ", "-1 | "};

    for (int r = 0; r < 3; r++) {
        int rowVal = rows[r];
        cout << labels[r];
        for (size_t k = 0; k < levels.size(); k++) {
            int cur = levels[k];
            if (k > 0) {
                int prev = levels[k - 1];
                if (prev != cur && rowVal >= min(prev, cur) && rowVal <= max(prev, cur))
                    cout << "|";
                else if (prev == cur && cur == rowVal)
                    cout << "-";
                else
                    cout << " ";
            }
            cout << (cur == rowVal ? "---" : "   ");
        }
        cout << "\n";
    }
}

int main() {
    string bits;
    cout << "Enter binary data (e.g., 1011001): ";
    cin >> bits;

    vector<int> unipolar, nrzL, nrzI, ami, manch, diffManch;

    int nrzILevel = 1;
    int lastOne = -1;
    int diffLevel = 1;

    for (size_t i = 0; i < bits.size(); i++) {
        int b = bits[i] - '0';

        // 1a. Unipolar NRZ: 1 -> +1, 0 -> 0
        int u = (b == 1) ? 1 : 0;
        unipolar.push_back(u); unipolar.push_back(u);

        // 1a/b. Polar NRZ-L: 1 -> +1, 0 -> -1
        int nl = (b == 1) ? 1 : -1;
        nrzL.push_back(nl); nrzL.push_back(nl);

        // 1b. Polar NRZ-I: 1 -> invert, 0 -> no change
        if (b == 1) nrzILevel = -nrzILevel;
        nrzI.push_back(nrzILevel); nrzI.push_back(nrzILevel);

        // 1b. Bipolar AMI: 0 -> 0, 1 -> alternating +1 / -1
        int a = 0;
        if (b == 1) { lastOne = -lastOne; a = lastOne; }
        ami.push_back(a); ami.push_back(a);

        // 1c. Manchester (IEEE 802.3): 0 -> +1,-1 | 1 -> -1,+1
        if (b == 0) { manch.push_back(1); manch.push_back(-1); }
        else        { manch.push_back(-1); manch.push_back(1); }

        // 1c. Differential Manchester: 0 -> transition at start, 1 -> no transition at start
        if (b == 0) diffLevel = -diffLevel;
        diffManch.push_back(diffLevel);
        diffLevel = -diffLevel; // mid-bit transition
        diffManch.push_back(diffLevel);
    }

    drawWave("1. Unipolar NRZ", bits, unipolar);
    drawWave("2. Polar NRZ-L", bits, nrzL);
    drawWave("3. Polar NRZ-I (Inverted)", bits, nrzI);
    drawWave("4. Bipolar AMI", bits, ami);
    drawWave("5. Manchester", bits, manch);
    drawWave("6. Differential Manchester", bits, diffManch);

    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Read an input binary string from the user.
2. Create six empty half-bit voltage lists (two entries per input bit) and
   initialize polarity state variables for NRZ-I, Bipolar AMI, and Differential
   Manchester.
3. Loop through each bit in the string:
   - Unipolar NRZ: map 1 -> (+1, +1) and 0 -> (0, 0).
   - Polar NRZ-L: map 1 -> (+1, +1) and 0 -> (-1, -1).
   - Polar NRZ-I: flip polarity on 1, retain polarity on 0; emit twice.
   - Bipolar AMI: map 0 -> (0, 0); on 1, flip alternating pulse polarity and emit twice.
   - Manchester: map 0 -> (+1, -1) and 1 -> (-1, +1).
   - Differential Manchester: flip level at start if bit is 0, record first half,
     then flip level at midpoint and record second half.
4. For each scheme, display the waveform row by row (+1, 0, -1):
   - Print aligned bit headers across the top.
   - For each voltage row, iterate across all half-bit slots, printing vertical
     '|' connectors whenever adjacent slots transition across that row and
     horizontal '---' bars wherever the signal matches that row's voltage.

================================================================================
EXPLANATION
================================================================================
This program generates voltage-level waveforms for six standard line-encoding
techniques directly in the console without needing a graphics library.

1. Uniform Half-Bit Representation (`main`):
   Because Manchester and Differential Manchester switch voltage halfway through
   every bit, each input bit is divided into two half-bit time intervals. Every
   scheme pushes two integers (`+1`, `0`, or `-1`) per bit into its `vector<int>`
   (`unipolar`, `nrzL`, `nrzI`, `ami`, `manch`, `diffManch`). For non-return
   schemes, both half-bits receive the same voltage level.

2. Encoding Logic & State Variables:
   - `unipolar` and `nrzL` depend only on the current bit `b`.
   - `nrzILevel` tracks the current polarity for Polar NRZ-I: seeing a `'1'`
     flips the polarity (`-nrzILevel`), whereas `'0'` leaves it unchanged.
   - `lastOne` starts at `-1` for Bipolar AMI, so the first `'1'` flips it to
     `+1`, the second to `-1`, and so on, while `'0'` stays at `0`.
   - `manch` uses IEEE 802.3 convention (`0` = high-to-low, `1` = low-to-high).
   - `diffLevel` tracks the line state for Differential Manchester: a `'0'` causes
     a transition at the start of the bit, a `'1'` does not, and a mid-bit flip
     (`diffLevel = -diffLevel`) always occurs for clock synchronization.

3. Row-by-Row Waveform Rendering (`drawWave`):
   `drawWave()` prints the bit header and then loops over three fixed voltage rows
   (`+1`, `0`, `-1`). For each half-bit `k`, it compares `prev = levels[k-1]` and
   `cur = levels[k]`. If they differ and `rowVal` falls between `min(prev, cur)`
   and `max(prev, cur)`, it prints `|` to draw the vertical edge; if the signal
   stays flat on that row, it prints `-` to join segments seamlessly; otherwise it
   prints a space, followed by `---` (if active on that row) or `   `.
================================================================================
*/
