# Experiment 1: Line Encoding

[Java](#2-how-to-perform-the-practical) · [C++](#c-implementation) · [Pseudocode](#pseudocode)

**Contents**
1. Aim
2. How to perform the practical
3. Important points / likely questions for this practical
4. The idea in plain English
5. Theory you need
6. Solution
7. How to run
8. Writing it from scratch in the exam
9. Viva questions

---

## 1. Aim

Write a program in C++/JAVA to implement – Unipolar NRZ, Polar NRZ, NRZ Inverted, Bipolar Encoding, Manchester Encoding and Differential Manchester Encoding.

---

## 2. How to perform the practical

Files needed: `LineEncoding.java` (in this folder, also printed in section 6).
Tools: Java and one terminal. **No Wireshark** in this experiment (nothing goes over the network).
The program prints **7 schemes**: Unipolar NRZ, Polar NRZ-L, Polar RZ, NRZ-I, Bipolar AMI, Manchester, Differential Manchester. (Polar RZ is an extra; the aim lists 6.)

### Sample inputs

| Run | Program asks | You type | What to point at |
|---|---|---|---|
| 1 (main) | `Enter bit string:` | `1011001` | all 7 waveforms for a normal mix of bits |
| 2 | `Enter bit string:` | `0000000` | NRZ, NRZ-I, AMI are flat lines; Manchester and Diff. Manchester still jump in every bit (self-clocking); Polar RZ also changes every bit |
| 3 (optional) | `Enter bit string:` | `1111` | NRZ-I flips every bit while Polar NRZ-L is flat |

Type the bits with **no spaces** (`1011001`, not `1 0 1 1 0 0 1`).

### Step 0: Check Java

Open **Command Prompt** (Start menu, type `cmd`, press Enter) and type:
```
java -version
javac -version
```
Both should print a version number. If `javac` is "not recognized", see the table at the end of this section. This program uses only `Scanner`, so it works on **any Java version, even Java 8**.

On Mac: open Terminal and run the same two commands.

### Step 1: Make a folder

Windows Command Prompt (Mac Terminal is the same):
```
mkdir lineenc
cd lineenc
```
Tip: `cls` clears the Command Prompt screen (on Mac it is `clear`).

### Step 2: Create the file

On Windows: open **Notepad** (or VS Code if the lab PC has it), paste the code of `LineEncoding.java`, then File > Save As. Go to the `lineenc` folder, set **"Save as type: All files"**, and type the name **`LineEncoding.java`**. If you leave "Text documents" selected, Notepad saves it as `LineEncoding.java.txt` and `javac` will not find it.

On Mac: `nano LineEncoding.java` (or VS Code), paste, save.

The file name must match `public class LineEncoding` exactly, including the capital L and E.

Check the file is there: `dir` on Windows (`ls` on Mac).

### Step 3: Compile

```
javac LineEncoding.java
```

No output means success. A file `LineEncoding.class` now appears in `dir`.

### Step 4: Run 1 with `1011001`

```
java LineEncoding
```
Type `1011001` and press Enter. The output starts like this (7 blocks in total, see section 7 for all of them):
```
Enter bit string: 1011001

Unipolar NRZ
Levels : +V 0 +V +V 0 0 +V
Bits      1     0     1     1     0     0     1  
+V      __ __|     |__ __ __ __|           |__ __
0            |__ __|           |__ __ __ __|     
-V                                               
...
Manchester
Levels : -V/+V +V/-V -V/+V -V/+V +V/-V +V/-V -V/+V
...
```
**📸 Screenshot** (scroll so all 7 schemes are captured; take two screenshots if needed).

### Step 5: Run 2 with `0000000` (the self-clocking demo)

```
java LineEncoding
```
Type `0000000`. Look at these blocks:
```
Polar NRZ-L
Levels : -V -V -V -V -V -V -V
+V                                               
0                                                
-V      __ __ __ __ __ __ __ __ __ __ __ __ __ __      <- flat line, receiver can lose count

Manchester
Levels : +V/-V +V/-V +V/-V +V/-V +V/-V +V/-V +V/-V
+V      __|  |__|  |__|  |__|  |__|  |__|  |__|  
0         |  |  |  |  |  |  |  |  |  |  |  |  |  
-V        |__|  |__|  |__|  |__|  |__|  |__|  |__      <- a jump in every bit = self-clocking
```
Unipolar NRZ and AMI sit flat at 0 V, NRZ-I sits flat at -V. Manchester and Differential Manchester still jump in the middle of every bit. **📸 Screenshot.**

### Step 6 (optional): Run 3 with `1111`

NRZ-I gives `+V -V +V -V` (a change for every 1), while Polar NRZ-L is flat at +V. **📸 Screenshot** if the examiner asks about NRZ-I.

### Step 7: Draw it on paper (if asked)

Many examiners want the waveforms drawn by hand. Copy them from the `Levels :` lines: `+V/-V` means "high in the first half, low in the second half".

### What to say to the examiner

> "Line encoding converts bits into voltage levels on the wire; it is a physical layer job. Every bit is split into two halves so all schemes fit in one array. Unipolar uses +V and 0 and has a DC component. Polar NRZ-L uses +V and -V. NRZ-I flips the level on a 1. Bipolar AMI sends 0 as 0 V and alternates +V and -V for 1s, so there is no DC. Manchester always has a jump in the middle of the bit, 0 is high to low and 1 is low to high, so it is self-clocking but needs double bandwidth. Differential Manchester also always jumps in the middle, and a 0 has an extra jump at the start. With 0000000 you can see NRZ is a flat line but Manchester still changes every bit."

### If something goes wrong

| Problem | Fix |
|---|---|
| Windows: `'javac' is not recognized as an internal or external command` | The JDK is not on PATH. Use the full path, for example `"C:\Program Files\Java\jdk-17\bin\javac" LineEncoding.java` (check the real folder name inside `C:\Program Files\Java\`), then run with `"C:\Program Files\Java\jdk-17\bin\java" LineEncoding`. Or ask the lab assistant which JDK is installed. |
| Windows: `javac: file not found: LineEncoding.java` | Notepad saved it as `LineEncoding.java.txt`. Run `dir` to check. Save again with "Save as type: All files", or run `ren LineEncoding.java.txt LineEncoding.java`. |
| Windows: you are in the wrong folder | `cd` into the folder where you saved the file. If it is on another drive, type the drive letter first, for example `D:` then `cd lineenc`. |
| Lab PC has **Java 8** | No change needed. This program uses only `Scanner`, `charAt` and arrays, which all work in Java 8. |
| `Could not find or load main class` | Compile first, run from inside the folder, type `java LineEncoding` (not `java LineEncoding.java`). |
| `class LineEncoding is public, should be declared in a file named...` | File name must be exactly `LineEncoding.java`. |
| Output only shows 1 bit | You typed spaces. `sc.next()` reads up to the first space. Type `1011001`. |
| Every bit treated as 0 | Compare with `'1'` (single quotes, a char), not `"1"`. |
| NRZ-I / AMI / Diff. Manchester wrong | Their "memory" variables (`nrziLevel`, `lastOne`, `dmanEnd`) must be declared **outside** the loop. |
| Manchester looks inverted vs textbook | Conventions differ. Ours is IEEE 802.3 (0 = high→low, 1 = low→high). Say which one you used. |
| Diff. Manchester missing the middle jump | The mid-bit jump is always there (`dman[h2] = -dman[h1]`); only the start-of-bit jump carries the data. |
| Waveform looks misaligned | Make the terminal wider, or use the `Levels :` line, which is enough to draw it by hand. |
| Short on time | Print only the `Levels :` line for each scheme and draw the waveforms on paper. |

---

## 3. Important points / likely questions for this practical

- **What is line coding?** Line coding is **turning 1s and 0s into voltage levels** that can travel on a wire. It is a **Physical Layer** job.
- **NRZ meaning?** NRZ means **Non Return to Zero**: the voltage **stays at the same level for the whole bit** and does not drop back to 0 V halfway.
- **NRZ-L vs NRZ-I?** In NRZ-L, **the level itself is the bit** (high = 1, low = 0). In NRZ-I, **a change means 1 and no change means 0**, so the receiver only watches for flips.
- **What is a DC component?** It means **the average voltage is not zero**, for example Unipolar sends +V for 1s but never anything negative. Unipolar has it. **AMI and Manchester do not**, because their +V and -V cancel out.
- **What is self-clocking?** It means **the signal changes often enough that the receiver can keep its own clock in step** just by watching the changes. Manchester and Differential Manchester **always change in the middle of every bit**, so they are self-clocking. My `0000000` run shows this: NRZ is a flat line, Manchester still jumps every bit.
- **Why does Manchester need double bandwidth?** Because it can **change the voltage up to two times in one bit** (once in the middle, sometimes once at the start). So the number of signal changes per second, called the **baud rate**, becomes **2 times the bit rate**.
- **Polar RZ?** In Polar RZ, each bit goes to +V (for 1) or -V (for 0) in the first half and then **returns to 0 V in the second half**. So every bit has a change and it is self-clocking, but it needs **3 voltage levels and double bandwidth**.
- **Where are they used?** **Manchester: 10 Mbps Ethernet.** **Differential Manchester: Token Ring.** **AMI: T1 phone lines.** **NRZ-I: USB and FDDI / 100BASE-FX fibre** (after 4B/5B coding).
- **AMI problem with long 0s?** In AMI a 0 is just 0 V, so **a long run of 0s is a flat line and the receiver loses count** of bits. It is fixed by **scrambling (B8ZS, HDB3)**, which swaps long runs of 0s for a special pattern that has pulses in it.
- **Advantage of Diff. Manchester?** Differential Manchester only checks **whether the signal changed or not** at the start of a bit, not whether it went up or down. So even if **the two wires get connected the wrong way round**, the bits are still read correctly. Normal Manchester would read every bit backwards.

---

## 4. The idea in plain English

Your laptop has bits: 1s and 0s. A copper wire does not understand "1" or "0". It only carries a voltage that goes up and down over time. **Line encoding** is the rule that says "for this bit, put this voltage on the wire". It lives in the Physical Layer.

Imagine a sender and a receiver connected by a wire. The sender has the bits `1011001`. It cuts time into equal slots, one slot per bit, and in each slot puts a voltage on the wire. The receiver looks at the wire once per slot and decides "that was a 1" or "that was a 0".

```
   Sender                  wire                     Receiver
  1011001  --> [encoder] --~~~~~~~~~~~~~~~~--> [decoder] --> 1011001
                          voltage over time
```

Sounds easy, but three problems show up, and every scheme in this experiment is an attempt to fix one or more of them:

1. **Losing count (synchronisation).** If the sender sends `0000000000` as a flat 0 V for a long time, the receiver sees a flat line. Was that 9 zeros or 10? The receiver's clock is never exactly the same as the sender's, so it can lose count. The fix: make sure the signal **changes often**, so the receiver can re-sync its clock on every change. A signal that carries its own clock like this is called **self-clocking**.
2. **DC component.** If the average voltage is not zero (for example, lots of +V and never -V), there is a DC part. Transformers and capacitors in the line block DC, so the signal gets distorted, and it also wastes power. The fix: use both +V and -V so they cancel out.
3. **Baseline wandering.** The receiver decides 1 or 0 by comparing with the average of what it has seen recently (the baseline). A long run of the same level drags that average, and the receiver starts making mistakes.

Now follow the same bits `1011001` through all six schemes. This is the real output of the program (a `|` is a voltage jump, `__` is the level the line sits at):

```
Unipolar NRZ
Levels : +V 0 +V +V 0 0 +V
Bits      1     0     1     1     0     0     1  
+V      __ __|     |__ __ __ __|           |__ __
0            |__ __|           |__ __ __ __|     
-V                                               

Polar NRZ-L
Levels : +V -V +V +V -V -V +V
Bits      1     0     1     1     0     0     1  
+V      __ __|     |__ __ __ __|           |__ __
0            |     |           |           |     
-V           |__ __|           |__ __ __ __|     

NRZ-I
Levels : +V +V -V +V +V +V -V
Bits      1     0     1     1     0     0     1  
+V      __ __ __ __|     |__ __ __ __ __ __|     
0                  |     |                 |     
-V                 |__ __|                 |__ __

Bipolar AMI
Levels : +V 0 -V +V 0 0 -V
Bits      1     0     1     1     0     0     1  
+V      __ __|           |__ __|                 
0            |__ __|     |     |__ __ __ __|     
-V                 |__ __|                 |__ __

Manchester
Levels : -V/+V +V/-V -V/+V -V/+V +V/-V +V/-V -V/+V
Bits      1     0     1     1     0     0     1  
+V        |__ __|     |__|  |__ __|  |__|     |__
0         |     |     |  |  |     |  |  |     |  
-V      __|     |__ __|  |__|     |__|  |__ __|  

Differential Manchester
Levels : -V/+V -V/+V +V/-V -V/+V -V/+V -V/+V +V/-V
Bits      1     0     1     1     0     0     1  
+V        |__|  |__ __|     |__|  |__|  |__ __|  
0         |  |  |     |     |  |  |  |  |     |  
-V      __|  |__|     |__ __|  |__|  |__|     |__
```

Read it like a story, scheme by scheme:

- **Unipolar NRZ** is the most obvious idea: 1 = +V, 0 = 0 V. NRZ means "Non Return to Zero": the level stays for the whole bit. Problem: average voltage is always above 0 (DC component), and long runs of 0s or 1s give a flat line (no sync).
- **Polar RZ** fixes the sync problem of NRZ-L: every bit returns to 0 V in the middle, so there is a change in every bit. The cost is 3 levels and 2x bandwidth (two signal changes per bit).
- **Polar NRZ-L** uses two voltages: 1 = +V, 0 = -V ("L" = Level: the level itself is the bit). Now +V and -V can cancel out, so less DC. But `0000000` is still a long flat line at -V, so sync and baseline wandering are still problems.
- **NRZ-I** (Inverted): the bit is told by a **change**, not a level. 1 = flip the level, 0 = stay. We start low (-V). In the example: first bit 1 flips to +V, 0 stays +V, 1 flips to -V, 1 flips to +V, 0 0 stay, 1 flips to -V. Long runs of 1s now give lots of changes (good), but long runs of 0s are still flat.
- **Bipolar AMI** (Alternate Mark Inversion): 0 = 0 V, 1 = a pulse that alternates +V, -V, +V... The 1s always cancel each other, so **no DC component**. Long runs of 0s are still flat (0 V), which real systems fix with scrambling (B8ZS, HDB3).
- **Manchester**: every bit is cut into two halves and there is **always a jump in the middle**. 0 = high then low, 1 = low then high (IEEE 802.3 convention). Since every bit has a jump, the receiver can never lose count: it is self-clocking and has no DC. The price: the signal changes up to twice per bit, so it needs about **double the bandwidth**.
- **Differential Manchester**: also always a jump in the middle (that is the clock). The bit is told by what happens at the **start** of the bit: 0 = a jump at the start, 1 = no jump at the start. We start with the line low. Bit 1: no jump at start, so first half is -V, then mid-jump to +V. Bit 0: jump at start (+V to -V), then mid-jump back to +V. And so on. Because it only looks at "was there a jump?", it still works if someone swaps the two wires (polarity does not matter).

The big picture in one line:

```
Unipolar -> Polar -> NRZ-I -> AMI           : fixing DC, step by step
Manchester / Diff. Manchester               : fixing sync (self-clocking), paying 2x bandwidth
```

## 5. Theory you need

### Conventions used in this program (textbooks differ, say which one you used!)

| Scheme | Rule used here | Note |
|---|---|---|
| Unipolar NRZ | 1 = +V, 0 = 0 V | |
| Polar NRZ-L | 1 = +V, 0 = -V | Some books (e.g. Forouzan's figure) draw 0 = +V, 1 = -V. Both are fine, just be consistent. |
| Polar RZ | 1 = +V for the first half, 0 = -V for the first half; second half always returns to 0 V | "Return to Zero": every bit goes back to 0 V in the middle. |
| NRZ-I | 1 = invert level, 0 = no change | Line assumed to start LOW (-V). USB uses the opposite NRZI rule (0 = change). |
| Bipolar AMI | 0 = 0 V, 1 = +V and -V alternately | First 1 is +V. Pseudoternary is the reverse (1 = 0 V, 0 alternates). |
| Manchester | 0 = high->low, 1 = low->high (IEEE 802.3) | G.E. Thomas convention is the opposite (1 = high->low). |
| Differential Manchester | Always a mid-bit jump. 0 = jump at start, 1 = no jump at start | Line assumed LOW before the first bit. Some books swap 0 and 1. |

### Comparison table

| Scheme | Levels | DC component? | Self-clocking? | Problem runs | Bandwidth (approx.) | Used in |
|---|---|---|---|---|---|---|
| Unipolar NRZ | 0, +V | Yes | No | long 0s and 1s | N/2 | Simple / old links, teaching |
| Polar NRZ-L | +V, -V | Less, but not zero for long runs | No | long 0s and 1s | N/2 | RS-232 style serial links |
| Polar RZ | +V, 0, -V | Less | Yes (a change in every bit) | none | N (2x) | Rarely used today; replaced by Manchester (same bandwidth, only 2 levels) |
| NRZ-I | +V, -V | Less | Partly (1s give changes) | long 0s | N/2 | 100BASE-FX and FDDI (after 4B/5B), USB (with bit stuffing) |
| Bipolar AMI | +V, 0, -V | No | No for 0s | long 0s | N/2 | T1 lines (with B8ZS), E1 uses HDB3 |
| Manchester | +V, -V | No | Yes | none | N (2x) | 10 Mbps Ethernet (10BASE-T) |
| Diff. Manchester | +V, -V | No | Yes | none | N (2x) | Token Ring (IEEE 802.5) |

N = bit rate. Manchester needs 2 signal changes per bit at worst, so its baud (signal) rate is 2x the bit rate.

### Words to know

- **Bit rate**: bits per second. **Baud rate / signal rate**: signal changes (signal elements) per second.
- **Self-clocking / self-synchronising**: the signal has enough transitions that the receiver can recover the clock from the data itself.
- **DC component**: non-zero average voltage. Bad because it cannot pass through transformers and wastes power.
- **Baseline wandering**: the receiver's running average drifts during long runs of the same level, causing wrong decisions.
- **Scrambling (B8ZS, HDB3)**: replace long runs of 0s with a special pattern (with deliberate "violations") so AMI stays in sync.
- **Block coding (4B/5B)**: map every 4 bits to a 5-bit code that never has too many 0s, then send it with NRZ-I.

## Pseudocode

**LineEncoding**

```cpp
int nrzi = -1, ami = -1, diffEnd = -1;
for (int bit : readBits()) {
    int polar = bit ? 1 : -1;
    if (bit) { nrzi = -nrzi; ami = -ami; }
    unipolar.add(bit, bit);
    nrzL.add(polar, polar); rz.add(polar, 0);
    nrzI.add(nrzi, nrzi);
    bipolar.addSame(bit ? ami : 0);
    manchester.add(-polar, polar);
    diffEnd = bit ? -diffEnd : diffEnd; diffManchester.add(-diffEnd, diffEnd);
}
printLevelsAndWaveforms();
```

## 6. Solution

File: `LineEncoding.java`

```java
import java.util.Scanner;

public class LineEncoding {

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        System.out.print("Enter bit string: ");
        String bits = sc.next();
        int n = bits.length();

        // Every bit is split into 2 halves, so each scheme has 2n levels.
        // A level is +1 (+V), 0 (0V) or -1 (-V).
        int[] uni = new int[2 * n], polar = new int[2 * n], rz = new int[2 * n], nrzi = new int[2 * n];
        int[] ami = new int[2 * n], man = new int[2 * n], dman = new int[2 * n];

        int nrziLevel = -1;   // NRZ-I: line starts LOW
        int lastOne = -1;     // AMI: last pulse was -V, so the first 1 becomes +V
        int dmanEnd = -1;     // Diff Manchester: line was LOW before the first bit

        for (int i = 0; i < n; i++) {
            int h1 = 2 * i, h2 = 2 * i + 1;      // first half, second half of bit i
            boolean one = bits.charAt(i) == '1';

            // Unipolar NRZ: 1 = +V, 0 = 0V
            uni[h1] = uni[h2] = one ? 1 : 0;

            // Polar NRZ-L: 1 = +V, 0 = -V
            polar[h1] = polar[h2] = one ? 1 : -1;

            // Polar RZ: 1 = +V, 0 = -V for the first half, then return to 0V
            rz[h1] = one ? 1 : -1;
            rz[h2] = 0;

            // NRZ-I: 1 = invert the level, 0 = keep the level
            if (one) nrziLevel = -nrziLevel;
            nrzi[h1] = nrzi[h2] = nrziLevel;

            // Bipolar AMI: 0 = 0V, 1 = +V and -V alternately
            if (one) {
                lastOne = -lastOne;
                ami[h1] = ami[h2] = lastOne;
            }

            // Manchester (IEEE 802.3): 0 = high->low, 1 = low->high
            man[h1] = one ? -1 : 1;
            man[h2] = -man[h1];

            // Differential Manchester: 0 = transition at start, 1 = no transition at start
            // (there is ALWAYS a transition in the middle)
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

    // Prints the level list and a 3-row ASCII waveform (+V, 0, -V) for one scheme
    static void show(String name, String bits, int[] lv) {
        System.out.println("\n" + name);

        // 1) Level of each bit, e.g. +V  or  +V/-V when it changes in the middle
        System.out.print("Levels :");
        for (int i = 0; i < bits.length(); i++) {
            String s = sym(lv[2 * i]);
            if (lv[2 * i + 1] != lv[2 * i]) s = s + "/" + sym(lv[2 * i + 1]);
            System.out.print(" " + s);
        }
        System.out.println();

        // 2) Waveform: bits on top, then one row per voltage level
        System.out.print("Bits   ");
        for (int i = 0; i < bits.length(); i++) System.out.print("   " + bits.charAt(i) + "  ");
        System.out.println();

        String[] label = {"+V     ", "0      ", "-V     "};
        for (int r = 0; r < 3; r++) {
            int row = 1 - r;                     // row value: +1, 0, -1
            System.out.print(label[r]);
            for (int k = 0; k < lv.length; k++) {
                int prev = (k == 0) ? lv[0] : lv[k - 1];
                // vertical edge '|' if the level jumps across this row
                boolean edge = prev != lv[k] && row <= Math.max(prev, lv[k]) && row >= Math.min(prev, lv[k]);
                System.out.print(edge ? "|" : " ");
                System.out.print(lv[k] == row ? "__" : "  ");
            }
            System.out.println();
        }
    }

    static String sym(int v) {
        return v == 1 ? "+V" : (v == 0 ? "0" : "-V");
    }
}
```

### Walkthrough, block by block

1. **Read input.** `Scanner` reads the bit string like `1011001`. `n` is the number of bits.
2. **Two halves per bit.** Manchester needs two levels per bit (first half, second half). To keep things uniform, every scheme gets an array of size `2n`. For the NRZ schemes both halves are simply the same. Levels are stored as numbers: `+1` for +V, `0` for 0 V, `-1` for -V. Using numbers makes "invert" just `-level`.
3. **Three "memory" variables.** Three schemes depend on the past, not just the current bit:
   - `nrziLevel` remembers the current NRZ-I level (starts at -1, low).
   - `lastOne` remembers the polarity of the last 1 in AMI (starts at -1 so the first 1 becomes +1).
   - `dmanEnd` remembers where Differential Manchester ended the previous bit (starts low).
4. **The main loop** goes over every bit once and fills all seven arrays:
   - Unipolar: `one ? 1 : 0`. Polar: `one ? 1 : -1`.
   - Polar RZ: first half `one ? 1 : -1`, second half always `0` (return to zero).
   - NRZ-I: if the bit is 1, flip `nrziLevel`; then write it.
   - AMI: if the bit is 1, flip `lastOne` and write it; a 0 stays 0 (Java arrays start as 0).
   - Manchester: first half is `-1` for a 1 (low) and `+1` for a 0 (high); second half is the opposite, which is the guaranteed mid-bit jump.
   - Differential Manchester: if the bit is 1, the first half equals where we ended (no jump); if 0, it is the opposite (jump at start). Second half is always the opposite (mid-bit jump). Then remember the end.
5. **`show()` prints one scheme.** First the level of each bit (`+V/-V` means it changes in the middle). Then the waveform: 3 rows for +V, 0, -V. For every half-bit it prints `__` on the row matching the level, and a `|` on the rows the signal crosses when the level jumps.
6. **`sym()`** just turns +1/0/-1 into the text `+V`, `0`, `-V`.

## 7. How to run

```bash
cd lab-exam/2-standalone-programs/01-line-encoding
javac LineEncoding.java && java LineEncoding
```

(The `&&` works in Windows Command Prompt too. When done, clean up with `del *.class` on Windows or `rm *.class` on Mac.)

Sample run with input `1011001`:

```
Enter bit string: 
Unipolar NRZ
Levels : +V 0 +V +V 0 0 +V
Bits      1     0     1     1     0     0     1  
+V      __ __|     |__ __ __ __|           |__ __
0            |__ __|           |__ __ __ __|     
-V                                               

Polar NRZ-L
Levels : +V -V +V +V -V -V +V
Bits      1     0     1     1     0     0     1  
+V      __ __|     |__ __ __ __|           |__ __
0            |     |           |           |     
-V           |__ __|           |__ __ __ __|     

Polar RZ
Levels : +V/0 -V/0 +V/0 +V/0 -V/0 -V/0 +V/0
Bits      1     0     1     1     0     0     1  
+V      __|        |__|  |__|              |__|  
0         |__|  |__|  |__|  |__|  |__|  |__|  |__
-V           |__|              |__|  |__|        

NRZ-I
Levels : +V +V -V +V +V +V -V
Bits      1     0     1     1     0     0     1  
+V      __ __ __ __|     |__ __ __ __ __ __|     
0                  |     |                 |     
-V                 |__ __|                 |__ __

Bipolar AMI
Levels : +V 0 -V +V 0 0 -V
Bits      1     0     1     1     0     0     1  
+V      __ __|           |__ __|                 
0            |__ __|     |     |__ __ __ __|     
-V                 |__ __|                 |__ __

Manchester
Levels : -V/+V +V/-V -V/+V -V/+V +V/-V +V/-V -V/+V
Bits      1     0     1     1     0     0     1  
+V        |__ __|     |__|  |__ __|  |__|     |__
0         |     |     |  |  |     |  |  |     |  
-V      __|     |__ __|  |__|     |__|  |__ __|  

Differential Manchester
Levels : -V/+V -V/+V +V/-V -V/+V -V/+V -V/+V +V/-V
Bits      1     0     1     1     0     0     1  
+V        |__|  |__ __|     |__|  |__|  |__ __|  
0         |  |  |     |     |  |  |  |  |     |  
-V      __|  |__|     |__ __|  |__|  |__|     |__
```

Two good extra demos for the examiner:

- Input `0000` in Manchester still gives a jump in every bit (self-clocking):

```
Manchester
Levels : +V/-V +V/-V +V/-V +V/-V
Bits      0     0     0     0  
+V      __|  |__|  |__|  |__|  
0         |  |  |  |  |  |  |  
-V        |__|  |__|  |__|  |__
```

- Input `1111` in NRZ-I flips every bit, while Polar NRZ-L would be one flat line:

```
NRZ-I
Levels : +V -V +V -V
Bits      1     1     1     1  
+V      __ __|     |__ __|     
0            |     |     |     
-V           |__ __|     |__ __
```

## 8. Writing it from scratch in the exam

### Skeleton to memorise

```java
import java.util.Scanner;
public class LineEncoding {
    public static void main(String[] args) {
        String bits = new Scanner(System.in).next();
        int n = bits.length();
        int[] uni = new int[2*n], polar = ..., rz = ..., nrzi = ..., ami = ..., man = ..., dman = ...;
        int nrziLevel = -1, lastOne = -1, dmanEnd = -1;
        for (int i = 0; i < n; i++) {
            int h1 = 2*i, h2 = 2*i+1;  boolean one = bits.charAt(i) == '1';
            uni[h1]   = uni[h2]   = one ? 1 : 0;
            polar[h1] = polar[h2] = one ? 1 : -1;
            rz[h1] = one ? 1 : -1;                rz[h2] = 0;
            if (one) nrziLevel = -nrziLevel;      nrzi[h1] = nrzi[h2] = nrziLevel;
            if (one) { lastOne = -lastOne;        ami[h1] = ami[h2] = lastOne; }
            man[h1] = one ? -1 : 1;               man[h2] = -man[h1];
            dman[h1] = one ? dmanEnd : -dmanEnd;  dman[h2] = -dman[h1];  dmanEnd = dman[h2];
        }
        show(...) for each array
    }
}
```

### Order to write it in

1. Read the bits and make the seven arrays of size `2n`.
2. Write the loop with the seven rules. Say each rule out loud as you write it: "1 plus, 0 zero", "1 plus, 0 minus", "plus or minus, then back to zero", "1 flip", "1 alternate", "0 high-low, 1 low-high", "0 jump at start".
3. Write `show()`: first the simple levels line (enough to get marks), then the 3-row waveform if time allows.
4. Compile and test with `1011001` and compare with the output in section 4.

### Time-saving fallback

If you are short on time, skip the ASCII waveform and only print the levels line. Then draw the waveforms by hand on paper from that output. The logic (the loop) is what the examiner checks.

### Common mistakes

- Forgetting that NRZ-I, AMI and Differential Manchester need a variable that remembers the past, declared **outside** the loop.
- Mixing up Manchester conventions. Decide one (IEEE: 0 = high->low) and state it.
- In Differential Manchester, forgetting the mid-bit jump is always there; only the start-of-bit jump carries the data.
- Comparing chars wrong: use `bits.charAt(i) == '1'` (single quotes), not `"1"`.

## 9. Viva questions

1. **What is line coding?** Line coding is **converting digital bits into a digital signal**, meaning voltage levels, so they can be sent on a wire. It is done at the **Physical Layer**.
2. **What does NRZ mean?** **Non Return to Zero.** The voltage **stays at one level for the whole bit** and does not go back to 0 V in the middle.
3. **Difference between NRZ-L and NRZ-I?** In NRZ-L, **the level is the bit**: +V means 1, -V means 0. In NRZ-I, **a flip means 1 and no flip means 0**. For example, `11` in NRZ-I is "flip, flip", not "high, high".
4. **What is a DC component and why is it bad?** A DC component means **the average voltage is not zero**. It is bad because **transformers and capacitors in the line block that steady part**, so the signal gets distorted, and it also wastes power. **Unipolar has it; AMI and Manchester do not**, because their +V and -V cancel out.
5. **What is baseline wandering?** The receiver decides 0 or 1 by **comparing the signal with the average it has seen recently** (the "baseline"). If the line **stays at one level for a long time, that average slowly drifts**, and the receiver starts reading bits wrongly.
6. **What is self-clocking / self-synchronisation?** Self-clocking means **the receiver can keep its clock in step just from the changes in the signal**, so no separate clock wire is needed. **Manchester and Differential Manchester** are self-clocking because they **always change in the middle of every bit**.
7. **Why does Manchester need double bandwidth?** Manchester **always jumps in the middle of each bit and sometimes also at the start**, so it can change **twice per bit**. That means the **baud rate (signal changes per second) is 2 times the bit rate**, so it needs about double the bandwidth.
8. **Where is Manchester used? Differential Manchester?** **Manchester: 10 Mbps Ethernet** (10BASE-T, IEEE 802.3). **Differential Manchester: Token Ring** (IEEE 802.5).
9. **Where is NRZ-I used?** In **100BASE-FX fibre Ethernet and FDDI**, after 4B/5B coding, and in **USB**. (USB uses the opposite rule: a 0 causes the flip.)
10. **Advantage of Differential Manchester over Manchester?** Differential Manchester only checks **whether the signal changed or not** at the start of a bit, not whether it went up or down. So even if **the two wires get connected the wrong way round** (every "up" becomes a "down"), the bits are still read correctly. Normal Manchester would read every bit backwards.
11. **What is bipolar AMI? Its problem?** In AMI, **a 0 is sent as 0 V and each 1 is sent as +V, -V, +V... taking turns**. The 1s cancel each other, so there is **no DC**, and two +V pulses in a row means an error happened. The problem is **a long run of 0s is a flat line, so the receiver loses sync** (loses count of the bits).
12. **How are long runs of 0s fixed in AMI?** By **scrambling**: a long run of 0s is replaced by a special pattern of pulses that the receiver recognises and turns back into 0s. **B8ZS replaces 8 zeros** (used in T1 lines, North America) and **HDB3 replaces 4 zeros** (used in E1 lines, Europe).
13. **What is 4B/5B?** 4B/5B is **block coding: every 4 data bits are replaced by a 5-bit code** that is chosen so it **never has more than 3 zeros in a row**. Then it is sent with NRZ-I, so there are always enough flips. Efficiency is 4/5 = **80%**.
14. **Which scheme has the lowest bandwidth?** **The NRZ schemes and AMI**, about **N/2** where N is the bit rate. Manchester needs about **N**, double that.
15. **Bit rate vs baud rate?** **Bit rate is bits sent per second. Baud rate is signal changes (signal elements) per second.** In NRZ they are equal; in Manchester the baud rate is 2 times the bit rate.
16. **Line coding vs modulation?** **Line coding turns digital data into a digital signal** (square voltage levels on a wire). **Modulation puts data onto an analog carrier wave**, like ASK, FSK or PSK used in radio.
17. **What is MLT-3?** MLT-3 is a **3-level scheme (+V, 0, -V) used in 100BASE-TX Ethernet**. **A 1 moves to the next level in the cycle 0, +V, 0, -V; a 0 stays where it is.** It changes slowly, so it needs less bandwidth.

## C++ implementation

Use [`LineEncoding.cpp`](LineEncoding.cpp).

Open a terminal in this experiment folder. The examples use C++17.

### Compile

**Windows (MinGW-w64 g++)**

```powershell
g++ -std=c++17 LineEncoding.cpp -o LineEncoding.exe
```

**Linux (g++)**

```bash
g++ -std=c++17 LineEncoding.cpp -o LineEncoding.out
```

### Run

| Program | Windows | Linux |
|---|---|---|
| LineEncoding | `.\LineEncoding.exe` | `./LineEncoding.out` |

Enter the same bit strings as in the Java practical, for example `10110010`. Compare the voltage levels and the three-row waveform for each of the seven schemes.

### Walkthrough

Each `vector<int>` contains 2n half-bit levels. The program tracks the current NRZ-I level, the last AMI pulse and the ending Differential Manchester level between bits.

### C++ viva questions

**Why use a `vector<int>` of size 2n?**

The input length is only known at runtime, and each bit needs one slot for each half of its waveform.
