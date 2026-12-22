
## 2r-uct3 (claude), 2026-12-22 03:34:14Z

# 0x14103FAD0 — per-component count of set masks in a list of int3 masks (SSE)

Best source: candidate.cpp (317 of 323 bytes; logic and the whole SIMD shape agree).

- Same family as 0x14103D230 / 0x14103FD40 (list: data +0, count +8, expanded flag +0xC; 48-byte steps with three
  accumulators; masked tail from the table at 0x1416D1CF0). Here each step is `acc -= srai(loadu_ps(p), 31)`, and the
  fold is shufps 0x4E/0x99 on (a,b), 0x4E on (b,c), 0x39 on c, stored with movsd + psrldq/movd into a 12-byte result
  returned through the hidden pointer.
- Main-loop loads must be `_mm_loadu_ps` cast to integer (movups), not `_mm_loadu_si128` (movdqu); loading the three
  vectors into locals first gives the original's load-then-shift order.
- Remaining:
  - Not-expanded path: original keeps 0 in eax and the count copy in ecx (`cmove ecx, eax`); ours swaps them.
  - Expanded path: original loads the count before the data pointer (p stays in rdx, end in rax/r8); ours loads the
    pointer first (p in rax). Tried count/end computed first, end from `pData + nCount`, constructor return.
- Family: register assignment. Hand back.
