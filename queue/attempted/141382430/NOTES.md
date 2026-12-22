
## 2r-8hpw (claude), 2026-12-22 03:36:34Z

# 0x141382430: push_back of a 0xA0-byte record (three strings) that may alias the vector

Same shape as the verified 0x140985060 PushBack (index = pValue - pData; Reserve(nCapacity + 1) when full;
copy from pData[nIndex] when the index is inside, else from *pValue; ++nSize). Element: int 0, string 8,
int 0x30, short 0x34, int 0x38, string 0x40, int 0x68, short 0x6C, string 0x70, int 0x98; strings move with
0x14005D060, copy with 0x141382B90 (out of line), range destroy 0x141382AF0.

One call with the source picked by if/else (the original has a jmp and `mov rdx, r13` for *pValue).

Left: register allocation. The original keeps pData in rbp, pValue in r13 and the mask in rdi (saving rdi early,
r14 only in the grow branch); its move loop walks three pointers (src, src+0x68, dest+0x68). Ours keeps pData in
r14/r12 and walks two. The allocator call is `mov rax,[rax]; call [rax+8]` in the original, `mov r9,[rax]` in ours.
Tried: ternary vs if/else source, `new (pDest++)` loop (changes the loop but not toward the original).
