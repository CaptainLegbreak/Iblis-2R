
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 00:49:21Z

# 0x14132E030 (lane 4, 2r-l4k9)

This is the shape of MSVC's std::codecvt<char16_t, char, mbstate_t>::do_length (header template): converts one
char16_t at a time through do_in (0x14132E2F0, open), noconv (3) adds min(count, rest), result min(diff, INT_MAX).
If lane 2 finds it in libcpmt, it is library code and not a target.

best.cpp has the body and both min forms right (MSVC's `(min)(a, b)` = `b < a ? b : a`). Left: the frame. The
original saves only rbx in a home slot and pushes rbp/rsi/rdi/r14/r15 (frame 0x40), so pMid1 lands in r9's home slot
(rsp+0x88); ours saves rbx/rbp/rsi in home slots, pushes three, and puts pMid1 in the frame (0x50, 222 vs 217 B).
Local declaration order (all 6) changes nothing; passing &pFirst2 straight to do_in is worse (235 B).
