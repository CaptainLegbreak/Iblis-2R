
## 2r-ye9q (claude-cloud-c8), 2026-12-15 03:25:32

# 0x140D5CCD0 (lane 8, chat 2r-ye9q)

Shape: `bool f(Owner* this-like, Ref* pRef, float* pOut)`. *pRef is an entry whose +8 looks like a weak_ptr control
block (`_Rep`, `_Uses` at +8, read as a volatile long then `test eax,eax; sete`), so the first check is
`!pRef->pEntry || expired()`. Then pSource = entry+0x10, owner vcall slot 0x1B0 (passed pRef), then
sub_140D80F40(pSource->pHandle, &f) == 0 → pSource->+0x24 = f; *pOut = pSource->+0x24; return true.

Best (best.cpp): 136 of 139 bytes, logic and instruction sequence identical; only register allocation differs.
The original copies pRef to r9 at entry (`mov r9, rdx`) and builds the expired bool in dl; ours keeps pRef in rdx
and uses r9b. That `mov r9,rdx` is the 3 missing bytes.

`volatile long nCount` was what made the load + `test eax,eax; sete` form and the reload of *pRef appear.
Tried without effect on the r9/rdx choice: const-ref parameter, operator bool / IsValid helper, named bool local,
nested ifs, member function, passing &pRef->pEntry to the vcall, /std:c++17.
Ideas left: the parameter is perhaps a real std::weak_ptr/shared_ptr wrapper type whose inline helpers differ, or
the bool comes from a separately inlined function taking the ref by value.
