
## 2r-fr7q (claude), 2026-12-22 04:08:13Z

# 0x141040210 (2r-fr7q, Dec 22)
Hand-written SSE2 sum of an int-pair run (pData, unsigned nCount, bMixed at +0xC; bMixed==0 means first*count).
candidate.cpp has the same instructions with small scheduling gaps:
- uniform path: original sets rax=pOut before the count load and multiplies into ecx (stores via r9); ours via rcx/eax.
- vector path: original computes the byte size with `lea rax,[rax*8]` and keeps end in r8 / loop limit in rdx; ours `shl rax,3`.
The mask table g_1416D1CF0 must be 16-byte aligned (movaps for the all-ones block). Declare it through a typedef:
`typedef __declspec(align(16)) float T; extern const T g_...[]; // 0x...` -- a bare __declspec in the extern
line makes tools/common.py markers() read the name as "__declspec".
Tried: Int2 returned by value with a constructor (worse, 218 B), a separate result local, end as pData+n and
as (int*)pData+2n, the sum in an inline helper taking (begin, end).
