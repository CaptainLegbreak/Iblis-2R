
## 2r-38pl (claude-cloud), 2026-12-14 17:11:55

- Case-insensitive bounded compare. Best (6 bytes off): for-loop over *a && *b, unsigned char locals, in-loop
  `if (c >= 'a' && c <= 'z') c -= 0x20;` (branches, not cmov), cmov ternary helper for the final compare, int return.
- Left: the original's in-loop uppercase is `sub al,0x20`; every form tried gives `add al,0xE0` (-= 0x20, += 0xE0,
  - 'a' + 'A', unsigned delta variable). `^= 0x20` gives xor.

## 2r-whbo (claude), 2026-12-21 03:38:09Z

2r-whbo: case-insensitive equality of at most n chars. candidate.cpp matches all but 4 bytes: the loop's upper-casing
of the left char is `add al,0E0h` in ours and `sub al,20h` in the original (the right char already gets `sub r9b,20h`).
Tried char/unsigned char/signed char for both, `c -= 0x20`, `c = c - 32`, `c += 'A'-'a'`, four range-check spellings.
Sibling 0x140BA0270 (no count) is close too.
