
## 2r-pty9 (claude), 2026-12-22 03:30:25Z

# 0x140556700 notes

Nearest-match search over the owner's handle list (newest first) with a pooled-record lookup and an SSE distance check.
Best candidate.cpp (295 vs 309 bytes) has the right control flow and the record pointer formed before the entry checks
(via an inlined TryGetRecord with an out reference). Remaining gaps:
- Retail loads the slot dword twice (once for the 0xFFFFF check, once for the record index); ours reuses one load.
  A plain dword, a pointer-returning helper and a 20/12 bitfield union all got merged into one load.
- Register allocation: retail keeps this in r14, the owner in rsi, the pool in r11, the handle in edi with a copy in ebx.
- Retail does not reload the closure's best-distance pointer before the store; a local reference fixed that.
