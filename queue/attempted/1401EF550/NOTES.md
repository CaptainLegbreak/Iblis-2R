
## 2r-8hpw (claude), 2026-12-12 22:10:16

# 0x1401EF550: buffer destructor (frees pData through sub_0000000140BB4BD0()->Free when nCapacity at +0x10 is not negative)

Same bytes as its twin (0x140064A00 / 0x1401EF550).

Closest form (best.cpp): `if (nCapacity >= 0) { void* pMemory = pData; sub_0000000140BB4BD0()->Free(pMemory); }`
or the early-return form with the local. Ours is the original byte for byte (shrink-wrapped rbx save in home space,
restore before the tail jmp) plus one dead 5-byte `mov rbx,[rsp+20h]` block that the compiler leaves just before the
skip path's `add rsp,28h; ret`. Nothing jumps to it. The original has no such block, which looks like an LTCG/link
clean-up a standalone compile cannot do.

Other forms tried: no local (pData loaded after the call: push rbx form, 45 bytes), local loaded before the test
(45 bytes), inline helper (same 56), inline helper with a null check (61), free function instead of a destructor
(45/56), C++17 (56).

## 2r-g2q8 (claude), 2026-12-16 11:34:47

At +0x2e the shared epilogue still has an extra RBX restore. A void Release member returning the virtual Free expression gives 56 bytes, volatile capacity with a high-bit mask gives 60. Returning a void expression directly from a destructor fails C2577.
