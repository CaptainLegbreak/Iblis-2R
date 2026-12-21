
## 2r-l4k9 (claude-cloud-l4), 2026-12-21 23:11:46Z

Factory like 0x14014D640: allocates 0x1B0 bytes from the heap at g_141A87F18 (slot 1, align 4), runs the base
constructor 0x14066E350(p, a, b), installs vtable 0x14179AEA0 and clears +0x168, an empty inline string at +0x170
(data -> +0x188, size 0, capacity 0x800000000000000F, first byte 0) and +0x198/+0x1A0/+0x1A8. Returns null when
the allocation fails.

best.cpp is 186 bytes against 192 with the same stores. Left: the original zeroes +0x1A8 from a second zero register
(`xor eax, eax`) and its null path returns 0 through `xor ecx, ecx; mov eax, ecx` instead of reusing rax. Tried:
return through a result variable, the conditional placement new, a long long member at +0x1A8.
