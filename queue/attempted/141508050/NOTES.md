
## 2r-8hy5 (claude), 2026-12-14 09:49:22

# 0x141508050 (fwrite-style write to stream)

Body matches except the imul operand registers: the original copies nSize (rdx) into rdi and multiplies by r8; MSVC here always copies nCount (r8) and multiplies by rdx. Tried nSize*nCount, nCount*nSize, a separate local, and `nBytes = nSize; nBytes *= nCount;`. All give the same 4-byte difference at +0x16. Likely LTCG/PGO register choice. best.cpp is in the attempt.
