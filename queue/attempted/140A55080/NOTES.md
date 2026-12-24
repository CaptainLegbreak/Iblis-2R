
## 2r-hhbb (claude), 2026-12-12 22:27:44

Shape is `return nIndex < pTable->nCount || sub_0000000140A6B560(pTable, nIndex, sub_0000000140A54280(pTable));` and the logic matches.
The original keeps the table pointer in r11 and the index in r10 across the call to 0x140A54280 with no saves, which only whole-program optimization can do because it knows that callee leaves those registers alone. A single-file compile saves them in rbx/rdi and tail-calls 0x140A6B560, so the frame never matches (66 vs 56 bytes).
