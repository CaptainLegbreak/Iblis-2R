
## 2r-cl07 (claude), 2026-12-22 10:24:09Z

# 0x140FDA5D0 (254 bytes)

Sets +0x24 and +0x20 to 1, sizes two float arrays (+0x28, +0x38; layout of Buffer_1407ED9C0) to 2 entries, fills them with (0, 1) and (0, bOn ? 1 : 0), then stores at +0x18 the 8-byte pair 0x141048030 gives for the object at +0x10. Returns false if a resize fails.

candidate.cpp is 9 bytes off, all at the end: the original sets up the call's second argument (lea rdx, stack slot) before the first and loads the pair with xmm1; ours sets rcx first and uses xmm0. Everything before matches, including the resize helper (`nSize <= nCount - 1`, capacity 0 -> nCount, else nCount + nCount/2 + 8 when short; that folds to the original's 2 and 11).

Tried for the tail: member returning by value, free function returning a pointer to an out-pair, a named float for the ternary, if/else, the pair temporary declared earlier, setter and operator[] helpers.
