
## 2r-8hy5 (claude), 2026-12-21 00:22:29

# 140A37190 four-part constructor (2r-8hy5)
Four parts at 0x00, 0x68, 0xA0, 0xC8, each with id = _InterlockedExchangeAdd(&g_141D0B0CC,1)+1 and cleared members;
pairs at 0x70, 0xA8 and the 32 bytes at 0xD8 are cleared with movups (arrays `= {}` reproduce that).
Remaining: the original zeroes 0x10 (q), 0x18 (d), 0x1C (b) and 0x48 (q) from a second zero register (eax) after the
first id, and stores 0x48 after 0x50/0x58. Tried NSDMI ints, an aggregate `= {}` (gives movups), inner classes with
constructors. Best is 211 vs 212.
