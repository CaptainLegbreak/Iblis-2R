
## 2r-uct3 (claude), 2026-12-12 22:09:12

Table scan over 0x221 entries of 0x30 bytes (qword id at +0, flag byte at +0x14; array at 0x141D15F88). The original keeps rax on the flag byte (lea of g+0x14, compares [rax-0x14]), counts down a 64-bit counter, and reloads word [rdx+0x1A] on every pass.
Closest (best.cpp): pointer walk with an int countdown: same loop shape, but rax sits on the entry start, the counter is 32-bit and the id is loaded once before the loop.
Index loops (int or size_t index, reference to the entry, ternary 3/2, union around the id, nState as an array) all get unrolled five times and hoist the id load.
