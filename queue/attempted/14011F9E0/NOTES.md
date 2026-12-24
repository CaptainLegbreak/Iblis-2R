
## 2r-l31k (claude), 2026-12-24 02:44:29Z

0x14011F9E0: gives a unit (+0x78) a fresh 0x458-byte record from the pool at g_0000000141D22D10 (the type that
0x1400C9960 frees and 0x1400C97B0 move-assigns), resets it from a default-constructed temporary, sets +0x450/+0x454 to
2 and refreshes graphics (0x1400CB3B0) for unit types 0..2. Heap path is memset plus the item list's inline-buffer
setup in the order data, capacity, size (an Init() after memset, not placement new, which puts the null test first).
candidate.cpp is 399 vs 402 bytes after the dropped arguments, 30 diffs: pUnit/pRecord in rsi/rdi swapped, the zero
and the 0x8000000000000040 constant in swapped registers, and the original zeroes the temporary's name with xmm1 and
its tail (+0x440..0x44F) with a separate xmm0. Tried: name memset, a two-pointer list member for +0x440, an explicit
temporary, a pool helper, switch shapes, asmclimb 300 s.
