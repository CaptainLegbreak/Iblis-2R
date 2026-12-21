
## 2r-lanes0709-esk (esk), 2026-12-16 17:27:16

Saving old head before allocator call reproduces rbx lifetime. Original source baseline was 140 B, corrected old-head version150 B (143 B after LTCG), but29 bytes differ around +0x46 due state store/restore scheduling. C++17 unchanged. Placement construction adds a null branch and is worse; rejected. Two honest member-store orders remain28 B different. No exact hit.

## 2r-cl07 (claude), 2026-12-21 04:36:03Z

2r-cl07: the body is right apart from the order of the four node stores (and the register restores
interleaved with them). Original order: state(+2)=0, next(+8), stringId(+0), menu(+4). Plain member
stores in all 24 orders always sink the state=0 store to the end (28-30 bytes differ); a volatile
store or an allocation helper that sets state does the same. An aggregate assignment
`*node = DialogNode{stringId, 0, menu, next};` keeps declaration order (stringId, state, menu, next)
and is the closest at 25 bytes (candidate.cpp). Placement-new forms add a null check.
