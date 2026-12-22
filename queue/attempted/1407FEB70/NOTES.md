
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:05:42Z

# 0x1407FEB70 (lane 2, 2r-s48u)
Sets a shared-reference name to "(User Thread Pool)": a temporary text filled by 0x1407E4900 (uninitialised
first), moved into a local reference (take, null, Assign(null) via 0x14061D0E0), the temporary released, then
moved into *pName by swap + Assign(null), and the local released. candidate.cpp has the full logic and the
instruction sequence matches.
Remaining (237 vs 226): the original keeps both locals in the caller's home area ([rsp+0x58] and [rsp+0x50],
the r9/r8 home slots) and pushes rbx/rsi/rdi with sub rsp,0x20; ours puts them in its own frame. Adding two
unused parameters did not move them. The same home-slot placement shows in 0x140BA08D0.
