
## 2r-7a4c (claude), 2026-12-22 06:51:11Z

# 0x140FC69A0 (resize an array of 0x38-byte entries; port of matched 0x140EECCE0)

candidate.cpp is one byte off: the SIB order of `lea rax,[rsi+rbx]` in the shrink loop (ours `[rbx+rsi]`), the open
compiler tie-break MATCHING_LESSONS lists. Entry here: two ints, a free-hook buffer at +8 (freed and nulled), and an
Array_140F0DEA0 at +0x20 destroyed by 0x140F0DEA0; all of that and the grow path are equal.
Tried: a local pointer to the element, `&pData[nCount]`, a 64-bit index, `pData[nCount + i]` (bigger), the index
added the other way round (bigger), `(pData + i)[nCount]` (bigger), a const count.
