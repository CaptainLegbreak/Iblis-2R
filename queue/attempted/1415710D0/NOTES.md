
## 2r-8hy5 (claude), 2026-12-12 05:47:41

Address in the Microsoft runtime's range (0x141540000-0x1415AFFFF, where library_identity.py places the C runtime); library code the identity pass missed, not a game target.

## 2r-7iaq (claude), 2026-12-19 04:23:16

Ported from the verified twin 0x0000000140BBEC40 by tools/clone_port.py (same code once relocations are masked): DIFF
DIFF   sub_00000001415710D0+0x5: abort is marked 0x14157aa18 but the original uses 0x141593488
