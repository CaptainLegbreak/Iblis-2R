
## 2r-hhbb (claude), 2026-12-12 22:07:34

Keeps the value in r10 and the constant 1 in dl across the call to 0x1413A58E0 (an ICU-style property trie lookup, leaf), and tests `dl` against the result afterwards: LTCG knew the leaf leaves rdx/r10 alone. Shape that compiles to the right logic: `if ((sub_1413A58E0(n, 1) >> 8) & 1) return true; return sub_1413A5450(n);`. Per MATCHING_LESSONS, defining both leaf callees in the unit as static __declspec(noinline) with their real bodies may reproduce it, but then both leaves must match too (0x1413A58E0 is longer than its listed size).
