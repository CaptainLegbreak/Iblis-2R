
## 2r-7a4c (claude), 2026-12-13 08:10:03

# Notes

When the manager's session (+0x50B4A8) is in state 1, calls 0x140C0FDC0(session, state) and tail-calls 0x140C42880
with that handler, the manager's target (+0x50B4D0, or the default source's +0x20) and pArg. The original keeps the
manager in r10 across the call to 0x140C0FDC0 (an LTCG-only custom convention: the callee is known not to touch r10)
and tail-calls; our per-unit build must keep it in rbx with a frame. Not reproducible without LTCG.
