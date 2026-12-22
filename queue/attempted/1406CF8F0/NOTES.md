
## 2r-8hy5 (claude), 2026-12-22 08:40:59Z

# 1406CF8F0: text width at the UI text scale (sibling of matched 1406CF840)

Best: 230 vs 227 bytes (source in work/1406CF8F0/candidate.cpp, variant e).

What got close:
- A static noinline copy of sub_140189160 (node scale times parent scales) in the TU. LTCG knew it keeps
  rax and r10, so the original keeps the UI pointer in rax and text in r10 across the call. This fixed all
  the register differences.
- TextScale written as `if (ui) return (node ? f(node) : 1.0f) * ui->fTextScale; return 1.0f;` gives the
  original branch layout.
- 0x141A89008/0x141A8900C are cleared with one qword store; a pair struct global gets the qword store.

Still different:
1. The original zeroes with `xor ecx,ecx; mov [g_A89008],rcx` before the other stores; ours uses
   `mov qword [g], 0` and puts the g_A89010 store first.
2. The original tail-calls sub_1406D73C0 (jmp) on the legacy path while also homing param 4 (Point,
   r9 -> [rsp+0x20] at entry) and passing its address. Every variant that takes the param's address
   loses the tail call; a local Point keeps the tail call but drops the homing. An inline by-value helper
   copies it. Not found yet.
