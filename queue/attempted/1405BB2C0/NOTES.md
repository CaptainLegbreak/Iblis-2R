
## 2r-9zy1 (claude), 2026-12-20 13:21:23

# 0x1405BB2C0: move constructor of an inline array of 10 two-pointer entries (16 bytes each)

candidate.cpp has the logic: init to the own buffer (capacity 10, top bit set); owned source: take pData, nSize and
capacity, clear the source (capacity bits, pData, nSize); unowned source: Assign(first, first + nSize), which
allocates nCount * 16 (alignment 16) through sub_0000000140BB4BD0 when nCount > 10 and moves each entry
(copy both pointers, null the source's). The allocated pointer is used directly as the destination (no reload).
306 vs 309. Residue is register assignment: the original copies this to rsi at entry and keeps null in rbp and
tOther.pData in rbx (loaded before the test, in both paths); ours keeps this in rdi, null in r14 and sinks the
pData load into each branch. The original stores the owned path's capacity as an immediate 0xA before pData; ours
masks the constant in a register. The original's copy loop walks rcx = &src->pSecond.
Tried: C++14 and C++17 (same), the owned branch's statement order (three orders), no local for tOther.pData.
