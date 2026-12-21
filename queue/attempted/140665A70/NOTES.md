
## 2r-8hpw (claude), 2026-12-21 22:31:11Z

# 0x140665A70: name lookup through a 128-byte inline string

Builds a 128-byte inline string from the name (the body of 0x1404D4970, inlined), hashes it with
0x140064860, masks by the bucket count at 0x141A88790, finds the node with 0x140069FB0 in the buckets at
0x141A88798, returns node+0x30 or null, then frees the string's heap storage when it owns one.

best.cpp is one byte off: the terminator store `pData[nLength] = 0` comes out as `[rbx+rax]`, the original
is `[rax+rbx]` (SIB byte 0x18 vs 0x03 at +0xb2). Everything else matches.

What got it this far:
- the original loads pData once after the constructor (rbp) and frees that value at the end, while the
  capacity bit is read from memory: write the free by hand with a saved pData, no class destructor;
- `nHash &= count - 1;` and pass nHash twice (a separate nIndex local loads the count into rcx instead).

Tried for the SIB order, no change: `*(n + p)`, `p + n` through a local, unsigned char cast, signed index,
long long length, the if/else form of the constructor, the bitfield form from 0x1404D4970,
`nSize = n; pData[nSize] = 0` (worse). Taking the string by value into an inline Find made a copy (436 bytes).
