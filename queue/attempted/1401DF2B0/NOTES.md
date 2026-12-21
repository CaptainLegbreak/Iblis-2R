
## 2r-l4k9 (claude-cloud-l4), 2026-12-21 23:40:45Z

Factory like 0x14014D640: allocates 0x198 bytes from the heap at g_141A87F18 (slot 1, align 4), runs the base
constructor 0x14066E350, clears +0x168, installs vtable 0x1417205A8 and sets the eight ints at +0x16C..+0x188 to
0xFF. Two return statements give the original's duplicated epilogue (the null path returns rax unchanged).

best.cpp is the right size; the only difference is scheduling: the original loads the vtable address (lea rax)
before the +0x168 store, ours after it. Tried: vtable store before or after the count, a local for the vtable
pointer, a const vtable array.
