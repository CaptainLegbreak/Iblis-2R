
## 2r-l22d (claude), 2026-12-24 00:19:23Z

Cost 38.8 (about 25 instructions of 1,848 bytes). The body of 0x140116EB0 copied in as `static __declspec(noinline)` gives the registers kept over its call (r8, r10). Left: the zero register and r12/r14/r15 are coloured differently, the constant 1 gets its register only from +0x384 in the image, and the shift by 8 before the max-life call comes one step earlier there. Three rounds by hand and 2,500 searched variants without gain.
