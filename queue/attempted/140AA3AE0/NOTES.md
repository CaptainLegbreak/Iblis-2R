
## 2r-cl1 (claude), 2026-12-11 18:01:02

ReadAdditionalAttributes: the whole control flow and every instruction kind matches (the D2R Storm accepts a partial
attributes file: nSize > nExpected needs extra flag bits, nSize < nExpected needs none and an exact multiple, then
nCount = (nSize-8)/nEntrySize; a missing file falls back to sub_140AA47C0 with 3 mapped to success). hFile is a local
(it lands in the r9 home slot, as in the original). Only register allocation differs: the original keeps pBlockTable
in r14 (pushed), pData in rbp (home slot), bDigest in r12, and the MD5 loop counts down with `sub r11, rbx` (rbx = 1 =
bResult); ours puts pBlockTable in rbp (pushed), pData in r15, bDigest in r14, so the prologue is 6 bytes shorter.
Tried: early `if` split, uint32 size, pointer-walking loops, declaration order, a named allocator local for Free.

## 2r-hard01 (claude), 2026-12-21 07:45:55Z

ReadAdditionalAttributes: the whole control flow and every instruction kind matches (the D2R Storm accepts a partial
attributes file: nSize > nExpected needs extra flag bits, nSize < nExpected needs none and an exact multiple, then
nCount = (nSize-8)/nEntrySize; a missing file falls back to sub_140AA47C0 with 3 mapped to success). hFile is a local
(it lands in the r9 home slot, as in the original). Only register allocation differs: the original keeps pBlockTable
in r14 (pushed), pData in rbp (home slot), bDigest in r12, and the MD5 loop counts down with `sub r11, rbx` (rbx = 1 =
bResult); ours puts pBlockTable in rbp (pushed), pData in r15, bDigest in r14, so the prologue is 6 bytes shorter.
Tried: early `if` split, uint32 size, pointer-walking loops, declaration order, a named allocator local for Free.
