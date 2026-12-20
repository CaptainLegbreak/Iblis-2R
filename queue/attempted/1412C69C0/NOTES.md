
## 2r-cz7q (claude), 2026-12-20 12:49:08

Constructor: bool +0 = true; two callbacks at +0x08/+0x30 (words 1..4 zero, word 0 = 1: `aWords()` then
`aWords[0] = 1` gives the original's order); strings (0x28 B, 16-char inline buffer, capacity 0x800000000000000F) at
+0x58, +0x80 (built by 0x14005CDA0 from g_14171D2C4 "/" with length `g[0] != 0`, as the original computes it),
+0xA8, +0xD0, +0xF8; +0x120 false; +0x128 15e9; +0x130 60e9.
Best source: same instructions, scheduling differs: (1) `sub rcx,-0x80` (&tPath) comes before the literal compare in
the original; (2) after the call, ours sinks the strings' nSize/nCapacity stores (and b120) to the end, the original
keeps them in member order. Tried capacity as bitfields and as a plain u64 (same), callback zeroing forms.
