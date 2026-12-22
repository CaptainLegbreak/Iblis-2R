
## 2r-uct3 (claude), 2026-12-22 03:55:52Z

# 0x141038870 — selection sort of 32-byte entries by their first float, largest moved to the back

Best source: candidate.cpp (319 vs 334 bytes, 29 diff lines; remainder loop and swap equal).

- For back = last-1 down to first+1: max = back; scan p from back-1 down to first, `if (!(max->x > p->x)) max = p`;
  if max != back, swap. Entry is four 8-byte parts with the shared empty constructor at 0x1403264A0; the swap only
  moves the first 8 bytes (temp = *max; *max = *back; *back = temp, as qwords).
- The `!(max > p)` form is what gives the remainder loop's comiss/cmovbe.
- Remaining: the original's 4x unrolled main block uses cmovae plus a running maxss for the first three steps;
  ours branches (ja/lea/movaps). Tried <=, >= with continue, ternary (stops unrolling, 206 bytes),
  float-tracking helper (205 bytes).
- Family: unrolled-loop if-conversion.
