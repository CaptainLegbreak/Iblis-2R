
## 2r-6yyw (claude), 2026-12-12 05:19:29

Zero for the stores is in edx (xor edx,edx) in the original, eax in ours. Tried: one 32-bit store vs two 16-bit stores at +0x80, store order (p28 first), an unused second parameter. Perhaps LTCG dropped a return value or a parameter that kept eax busy.
