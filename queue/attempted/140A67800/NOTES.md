
## 2r-7a4c (claude), 2026-12-12 06:47:08

# 0x140A67800

Tests a mask word against the result of 0x1413A58E0(value, key). The original keeps the object pointer in r10
across the call because LTCG knew the callee leaves r10 alone; a standalone unit saves it in rbx instead
(32 bytes against 30). Same family as MATCHING_LESSONS "A value kept in r10/r11 across a call".
Best candidate: `return (p->nBits & sub_00000001413A58E0(nValue, p->nKey)) != 0;`
