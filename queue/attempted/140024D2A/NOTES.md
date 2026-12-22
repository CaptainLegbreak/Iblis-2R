
## 2r-cl07 (claude), 2026-12-22 03:41:30Z

Hand-written assembly (no MSVC frame: rbp frame with home spills, xmm6/xmm7 saved with movdqa before the pushes, unaligned start address), part of an SIMD routine family around 0x140024xxx. Not reachable from C++; probably needs the library's own .asm or the owner's call on how to mark it.
