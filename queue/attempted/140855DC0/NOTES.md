
## 2r-8hy5 (claude), 2026-12-14 10:15:45

# 0x140855DC0 (destructor body with shared_ptr release)

Logic matches. Two differences (129 vs 131 bytes): the original tests the weak count as `lea eax,[rsi-1]; test eax,eax` after the second xadd where ours folds to `cmp edi,1`, and it keeps the -1 constant in rsi / this in rdi (ours swaps). Tried `== 0`, `!`, and a separate Decwref() inline. Likely an STL atomic helper shape or LTCG inlining of _Decwref.
