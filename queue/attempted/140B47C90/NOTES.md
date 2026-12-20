
## 2r-q7hd (claude-cloud), 2026-12-20 00:07:35

# 0x140B47C90 notes (lane 2r-q7hd)

Retry backoff: a 5 s delay doubled once per earlier attempt (stops past 120 s), the attempt time from the inline
TIME_GetNanoseconds (copied from 0x1400394C0), then delay = min(delay, 120 s) scaled by the double argument,
attempts + 1. candidate.cpp has every instruction in place; the only difference is a register swap: the original
keeps the delay in rbx and the counter value in rdi, ours the other way round. Tried: `if (d < max) max = d`
(best), ternary and template min, declaration order, int loop counter, while loop, a named local for the time.
