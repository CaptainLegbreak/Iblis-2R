
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:32:53

# 0x140C6E860

Calls 0x140C22B60(pSource, nKind, &result) with a zeroed {int, ptr, ptr} result, copies it into this->pState
(+0x28, +0x10, +0x18), and sets this->nState(+0x18) = 3 when nKind == 4 or the status is non-zero. Structure is
right. Retail keeps nKind in eax across the call (LTCG knew the callee leaves it alone); our build has to save it in
a callee-saved register (118 vs 108 bytes). Volatile register kept across a call; released.
