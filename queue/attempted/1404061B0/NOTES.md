
## 2r-f12o (claude), 2026-12-16 14:20:22

# 0x1404061B0 (2r-f12o)

Shape solved (candidate/best): pArray = pOwner->+8 ({u64* pData; u64 nSize}); nKey = *pKey; inline lower_bound over
[pData, pData+nSize) with `pMid = pFirst + (pLast - pFirst) / 2` (signed /2 gives the test/jns/inc/sar), unsigned
compare; if found and equal return true; else sub_14023D3A0(pArray, &tSlot) fills a 32-byte local (two pointers
used, frame 0x40 needs the 4-qword struct), `if (first == last) *last = key; else *first = key;`, return true.

Remaining 3-byte diff: register allocation around the loop. The original does not keep pData live through the
loop: pArray r9, first r8, last rdx, mid rcx, and after the loop it reloads both pData and nSize from pArray.
Ours keeps pData in r9 (pArray r10, first rcx, last r8, mid rdx) and reloads only nSize; otherwise identical.
Tried (no change): inline LowerBound helper vs open loop, begin()/end() members, &pData[nSize], end/begin
named first, key read before/after pArray, key by const& (worse), `nKey <= *pMid` inverted branch, for(;;) loop,
inline Find wrapper (registers permute but data still kept), C++17, by-value Array copy (SSE load, worse),
index-difference end check (147 B, different regs). Next idea: a real container type with iterator classes, or
the search living in a separate (LTCG-inlined) member taking the array by pointer.
