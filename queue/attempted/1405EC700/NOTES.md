
## 2r-7a4c (claude), 2026-12-22 08:12:41Z

# 1405EC700 — whether a unit has no live cached instance (shared_ptr from the cache, handle check 1401B4DB0)

Status: 259 vs 256 (candidate.cpp). Matches: the Find member at 140559CD0 returns a shared pointer whose
destructor keeps the count block in a local (`xadd == 1` twice). It's move-assigned into a local
Shared_14057A710 through 140097000, and that local's destructor (the 14057A710 form, `n-1 == 0`) runs at
the end. The prologue and esi = -1 match.

What's left:
- the original keeps the instance pointer in rbx across the call to 1406DB100. Ours reloads it from the
  local after the call (the local's address escaped to 140097000). The original seems to rely on LTCG
  knowing 1406DB100 writes no memory.
- the original frame is 0x50 with the locals at +0x30 and +0x40; ours is 0x40 (+0x20/+0x30).
