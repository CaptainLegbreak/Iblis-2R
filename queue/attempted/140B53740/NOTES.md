
## 2r-pty9 (claude), 2026-12-19 23:37:00

# 0x140B53740 strtoll-style parser with overflow flag

Logic is complete in candidate.cpp. Ours is 357 bytes against 360. Remaining gaps:
- The original keeps the base in ebx and the digit in r8d; ours puts the base in r11d
  and saves r15 instead of rbp.
- After the loop the original branches (`cmp; jne; xor r10b, r10b`) to clear the
  overflow flag when the value equals the clamp limit; every form tried here turns
  that into a cmov.
What helped: the `*p == 'x' || *p == 'X'` test (gives `sub cl, 0x58; test cl, 0xdf`),
and the overflow update written as `b = (long long)v < prev ? true : b` (gives the
original's cmovl inside the loop).
