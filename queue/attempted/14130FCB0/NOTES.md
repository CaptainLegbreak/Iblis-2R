
## 2r-m19c (claude), 2026-12-22 11:25:04Z

Same size (751), 35 bytes off: rsi and rdi are swapped through the whole function (original: the source argument, the old count and the list in rsi, zero
in a late-saved rdi). That is with the callback's Get() written `if (!heap) return this; return heap`; the `?:` form of the solved twins
(0x141316820) gives the original's branch order but moves the zero into r14 (749 bytes).
Tried: every Get() form, MakeShared by value/reference/const, four forms of the shared pointer's move assignment, noalias on the constructor,
Push and 0x14008F8C0, both allocator headers, automut depth 2.
