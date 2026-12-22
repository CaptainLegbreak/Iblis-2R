
## 2r-7a4c (claude), 2026-12-22 19:09:59Z

# 0x1400DF4E0 notes

Loads a unit's mode once (it is what 0x1400DF620 calls): gets type/class/mode (null unit: 6, -1, 0; type <= 1 with
an animation uses +0x58 else +0xC), runs 0x140293F90(unit, &type, &class, &mode, <dropped 5th>), asserts the class
record (0x14006CB50(version +0x1BD or 0, class)) has the mode bit (+0xF0, g_dwBitMasks), returns 0 when the unit's
mode slot (+0x78, 2-byte entries) is already marked or 0x1400DF2A0(unit, mode) fails, else marks it and returns 1.

The three locals live in home slots (mode in rcx's, class in r8's, type in r9's). best.cpp declares 0x140293F90
with its 5th parameter so match.py's stackargs pass compiles it without the dropped store (294 vs 307 bytes then).
Left: home-slot assignment order (cl gives type r8's, class rcx's, mode r9's in every declaration order), nMode in
rdi instead of rsi with rdi saved late, and a shorter body. The sibling 0x1400DF620 handled the same frame with
params + a 16-byte copy; that was not tried here. Callee 0x1400DF2A0 is still open.
