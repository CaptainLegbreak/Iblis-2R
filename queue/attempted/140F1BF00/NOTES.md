
## 2r-5d28 (claude), 2026-12-22 04:07:22Z

# 140F1BF00 iterative quicksort of 8-byte entries by unsigned key

best.cpp is 635 bytes against 674. It is the CRT-style quicksort (28-deep explicit stack of low/high slots whose
constructor is the shared zeroing ctor at 0x1407E3970, cutoff 12, median of three, equal-key skipping) and the
control flow matches.
Left:
- Register assignment: retail keeps lo in rbx, hi in r9, the stack index in rsi (reusing the second ctor loop's counter),
  the end pointer in rdi; ours puts them in r14, r11, rbx.
- Selection-sort scan: retail's trip count is ((hi - lo - 1) >> 3) + 1 computed from the running max pointer; ours
  computes it from 7 - lo + (hi - 8). `p >= lo` loops compile as compare loops (619 bytes); `p > lo; --p` gives the count form.
- Retail keeps two copies of mid (rdi, r11) for the `mid == higuy` cmov.
- Retail has more loop-alignment nops (about 30 bytes of the gap).
Probably a templated sort over an iterator class with a predicate; worth trying that shape next.
