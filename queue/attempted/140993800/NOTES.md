
## 2r-5d28 (claude), 2026-12-13 06:40:15

Appends an entry (owner, type 2, 16-byte color from 0x1418250C0, mode 1 or 3) to a counted list and tail-calls 140980790(list owner, item, 9). Original loads the color with movaps early and stores before the mode compare; ours compares first. Tried: align(16) color type, swapped ternary.
