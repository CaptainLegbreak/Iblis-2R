
## 2r-l6q7 (claude), 2026-12-16 15:03:52

Constructor: base ctor 0x14066E350(this, a1, a2), vtable 0x141795CE8, seven zeroed pointers at +0x168..+0x198,
two flag bytes at +0x1A0 (0, 1: stored as one word 0x100), an empty short string at +0x1A8 (buffer +0x1C0,
capacity 0x800000000000000F), a zeroed 16-byte pair at +0x1D0 and a byte at +0x1E0.

best.cpp has the same size (151) and the same instructions; only the order differs. The original stores
+0x188..+0x198 and the vtable before the string, and +0x168..+0x180 after the string's pointer. Every member
in the initialiser list (best.cpp) puts all seven pointers together; splitting them between list and body
brings back register zero stores (149 bytes). Reading the two flag bytes as a word gave 152.
