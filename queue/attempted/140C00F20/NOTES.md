
## 2r-7a4c (claude), 2026-12-13 08:10:03

# Notes

When the manager's session (+0x50B4A8) is in state 1, calls 0x140C0FDC0(session, state) and tail-calls 0x140C42880
with that handler, the manager's target (+0x50B4D0, or the default source's +0x20) and pArg. The original keeps the
manager in r10 across the call to 0x140C0FDC0 (an LTCG-only custom convention: the callee is known not to touch r10)
and tail-calls; our per-unit build must keep it in rbx with a frame. Not reproducible without LTCG.

## 2r-fr7q (claude), 2026-12-21 05:19:30Z

## 2r-fr7q, 2026-12-21
The r10 problem from the earlier attempt goes away when the callee 0x140C0FDC0 is defined in the unit as
`static __declspec(noinline)` (it is a MurmurHash3-fmix64 bucket lookup of the key at g_14199BD18 in the session's
power-of-two hash map at +0x38/+0x40, chain walk on node+8, value at node+0x10; one parameter). best.cpp has that.
Left: (1) the caller tests the session's state via edx (`mov edx,[rax+0x50819C]; cmp edx,1`) and reloads the session
pointer into rcx for the call, ours folds the compare to memory and reuses rcx (9 bytes); (2) the helper's scheduling:
the original loads nBuckets right after the first multiply and does the last `h ^= h>>33` in place, and its chain walk
is not rotated (cmp/je/mov/jmp). Tried an explicit mask local and a for(;;) return loop.
