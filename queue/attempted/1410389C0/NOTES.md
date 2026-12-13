
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:21:24

# 0x1410389C0

Cached curve value plus two offsets, clamped to [0, 1]. Retail loads pType->f78 into xmm1 before the call to
0x141005740 and still uses xmm1 after it: LTCG knew the callee leaves xmm1 alone. Our build has to save it in xmm6
(113 bytes vs 107). Volatile register kept across a call; released. Candidate is otherwise structurally right.
