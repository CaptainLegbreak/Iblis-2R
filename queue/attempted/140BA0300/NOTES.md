
## 2r-38pl (claude-cloud), 2026-12-14 17:11:55

- Case-insensitive bounded compare. Best (6 bytes off): for-loop over *a && *b, unsigned char locals, in-loop
  `if (c >= 'a' && c <= 'z') c -= 0x20;` (branches, not cmov), cmov ternary helper for the final compare, int return.
- Left: the original's in-loop uppercase is `sub al,0x20`; every form tried gives `add al,0xE0` (-= 0x20, += 0xE0,
  - 'a' + 'A', unsigned delta variable). `^= 0x20` gives xor.
