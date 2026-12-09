// Experiment 1: Line Encoding Schemes in C++ using a 2D Matrix
// Implements: Unipolar NRZ, Polar NRZ-L, Polar NRZ-I (Inverted),
//             Bipolar AMI, Manchester, Differential Manchester
// Windows: g++ exp01_line_encoding_2d_matrix.cpp -o line_encoding_2d.exe
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// Maps voltage (+1, 0, -1) to 2D matrix row index (0, 1, 2)
int levelToRow(int level) {
    if (level == 1)  return 0;  // +1 V (top row)
    if (level == 0)  return 1;  //  0 V (middle row)
    return 2;                   // -1 V (bottom row)
}

// Builds a 3 x cols 2D character matrix and prints the waveform
void drawMatrix(const string& title, const string& bits, const vector<int>& levels) {
    int slots = (int)levels.size();   // 2 half-bit slots per bit
    int slotWidth = 4;                // 1 edge col + 3 horizontal cols per half-bit
    int cols = slots * slotWidth;

    // 2D matrix: 3 voltage rows (+1, 0, -1) x cols time columns
    vector<vector<char>> grid(3, vector<char>(cols, ' '));

    for (int k = 0; k < slots; k++) {
        int col = k * slotWidth;
        int curRow = levelToRow(levels[k]);

        // Draw vertical transition edge '|' in column 0 of this slot if level changed
        if (k > 0) {
            int prevRow = levelToRow(levels[k - 1]);
            if (prevRow != curRow) {
                int top = min(prevRow, curRow);
                int bot = max(prevRow, curRow);
                for (int r = top; r <= bot; r++) {
                    grid[r][col] = '|';
                }
            } else {
                grid[curRow][col] = '-';
            }
        } else {
            grid[curRow][col] = '-';
        }

        // Fill the 3 horizontal signal columns of this half-bit in the 2D matrix
        for (int c = 1; c < slotWidth; c++) {
            grid[curRow][col + c] = '-';
        }
    }

    cout << "\n--- " << title << " ---\n";
    cout << "Bits : ";
    for (size_t i = 0; i < bits.size(); i++) {
        cout << "   " << bits[i] << "    ";
    }
    cout << "\n";

    const char* rowLabels[3] = {"+1 | ", " 0 | ", "-1 | "};
    for (int r = 0; r < 3; r++) {
        cout << rowLabels[r];
        for (int c = 0; c < cols; c++) {
            cout << grid[r][c];
        }
        cout << "\n";
    }
}

int main() {
    string bits;
    cout << "Enter binary data (e.g., 1011001): ";
    cin >> bits;

    for (char c : bits) {
        if (c != '0' && c != '1') {
            cout << "Invalid input: please enter only 0s and 1s.\n";
            return 1;
        }
    }

    vector<int> unipolar, nrzL, nrzI, ami, manch, diffManch;

    int nrzILevel = 1;    // initial polarity for Polar NRZ-I
    int lastOne   = -1;   // alternates +1 / -1 for each '1' in Bipolar AMI
    int diffLevel = 1;    // incoming line level for Differential Manchester

    for (size_t i = 0; i < bits.size(); i++) {
        int b = bits[i] - '0';

        // 1. Unipolar NRZ: 1 -> +1, 0 -> 0
        int u = (b == 1) ? 1 : 0;
        unipolar.push_back(u);
        unipolar.push_back(u);

        // 2. Polar NRZ-L: 1 -> +1, 0 -> -1
        int nl = (b == 1) ? 1 : -1;
        nrzL.push_back(nl);
        nrzL.push_back(nl);

        // 3. Polar NRZ-I (Inverted): 1 -> invert level, 0 -> keep level
        if (b == 1) nrzILevel = -nrzILevel;
        nrzI.push_back(nrzILevel);
        nrzI.push_back(nrzILevel);

        // 4. Bipolar AMI: 0 -> 0, 1 -> alternate +1 / -1
        int a = 0;
        if (b == 1) {
            lastOne = -lastOne;
            a = lastOne;
        }
        ami.push_back(a);
        ami.push_back(a);

        // 5. Manchester (IEEE 802.3): 0 -> +1 then -1, 1 -> -1 then +1
        if (b == 0) {
            manch.push_back(1);
            manch.push_back(-1);
        } else {
            manch.push_back(-1);
            manch.push_back(1);
        }

        // 6. Differential Manchester: 0 -> flip at start, 1 -> no flip at start; always flip mid-bit
        if (b == 0) diffLevel = -diffLevel;
        diffManch.push_back(diffLevel);
        diffLevel = -diffLevel;
        diffManch.push_back(diffLevel);
    }

    drawMatrix("1. Unipolar NRZ", bits, unipolar);
    drawMatrix("2. Polar NRZ-L", bits, nrzL);
    drawMatrix("3. Polar NRZ-I (NRZ Inverted)", bits, nrzI);
    drawMatrix("4. Bipolar AMI", bits, ami);
    drawMatrix("5. Manchester", bits, manch);
    drawMatrix("6. Differential Manchester", bits, diffManch);

    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Read a binary string from the user and verify that every character is 0 or 1.
2. Prepare six empty signal sequences (each bit will produce two half-bit voltage
   samples so mid-bit transitions can be represented uniformly).
3. Initialize state trackers:
   - current polarity for NRZ-I (starts high)
   - previous '1' polarity for Bipolar AMI (starts negative so first '1' goes +1)
   - current line level for Differential Manchester (starts high)
4. For each bit in the binary string:
   - Unipolar NRZ: output +1/+1 for bit 1, or 0/0 for bit 0.
   - Polar NRZ-L: output +1/+1 for bit 1, or -1/-1 for bit 0.
   - Polar NRZ-I: invert polarity if bit is 1, keep it unchanged if bit is 0;
     output that polarity for both half-bits.
   - Bipolar AMI: output 0/0 for bit 0; for bit 1, alternate polarity (+1, -1, ...)
     and output it for both half-bits.
   - Manchester (IEEE 802.3): output +1 then -1 for bit 0, or -1 then +1 for bit 1.
   - Differential Manchester: invert level at the bit boundary only when bit is 0,
     record first half-bit, then always invert at the middle for the second half-bit.
5. Render each encoded sequence using a 3-row 2D character matrix:
   - Allocate a 3 x (total_slots * 4) matrix initialized with spaces, where rows
     0, 1, and 2 correspond to voltages +1, 0, and -1.
   - For each half-bit slot, map its voltage to a row, draw vertical '|' bars
     between the previous row and current row whenever the voltage changes, and
     fill the horizontal '-' segment across the slot width.
   - Print the bit header followed by each row of the 2D matrix.

================================================================================
EXPLANATION
================================================================================
This program converts a user-entered binary bitstring into digital waveforms for
six standard physical-layer line encoding schemes and displays them using an
explicit 2D character matrix.

1. Input Validation & Data Preparation (`main`):
   First, the program reads `bits` and checks that every character is `'0'` or
   `'1'`. Because Manchester and Differential Manchester split every bit period in
   half with a mandatory mid-bit transition, the program stores two voltage
   integers per bit in six `vector<int>` lists (`unipolar`, `nrzL`, `nrzI`, `ami`,
   `manch`, `diffManch`). Schemes that hold a constant voltage across the full bit
   simply push the same level twice so every scheme has length `2 * bits.size()`.

2. Encoding Rules Inside the Loop:
   - Unipolar NRZ uses only `+1` and `0` (positive voltage vs zero).
   - Polar NRZ-L uses `+1` and `-1`, eliminating the 0V idle level.
   - Polar NRZ-I uses `nrzILevel` to remember the previous voltage: a `'1'`
     inverts it (`-nrzILevel`), whereas a `'0'` keeps the line flat.
   - Bipolar AMI keeps `'0'` at `0V`, while every `'1'` flips `lastOne` so pulses
     alternate `+1` and `-1`, cancelling DC buildup on the cable.
   - Manchester follows IEEE 802.3: `'0'` transitions high-to-low (`+1, -1`) and
     `'1'` transitions low-to-high (`-1, +1`), guaranteeing clock recovery.
   - Differential Manchester encodes data in the *presence or absence of a
     transition at the start* of the bit (`diffLevel = -diffLevel` if `b == 0`),
     followed by an unconditional mid-bit flip for synchronization.

3. 2D Matrix Plotting (`levelToRow` and `drawMatrix`):
   `levelToRow()` converts voltages `+1, 0, -1` into matrix row indices `0, 1, 2`.
   `drawMatrix()` allocates `grid[3][cols]` where each half-bit occupies 4 columns:
   column `0` handles the transition edge (drawing `|` vertically from `min` to
   `max` row if the voltage changed, or `-` if flat), and columns `1..3` draw `---`
   on the active voltage row. Finally, the program prints the aligned bit labels and
   all three matrix rows (`+1 |`, ` 0 |`, `-1 |`) to form crisp ASCII square waves.
================================================================================
*/
