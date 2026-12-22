
## 2r-m14k (claude), 2026-12-22 09:50:50Z

The 96-byte version of 0x140267C40 (same family as 0x14111A8F0): only `this` and the source's end pointer are swapped (rdi and rsi).
About 130 more combinations tried here without effect: copies of either pointer, the count through a helper, three allocation spellings, five
loop forms, C++14 and C++17.
