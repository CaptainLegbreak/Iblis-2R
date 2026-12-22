
## 2r-s48u (claude-cloud-l2), 2026-12-22 04:31:48Z

# 0x140B2C6D0 — hash context Update (64-bit bit count, 5-word state, 64-byte block)

candidate.cpp matches all but 4 bytes: two prologue register copies come in the other order (original:
`mov r14,rcx` before `mov rbx,rdx`; ours the reverse). The first copy loop needs an unsigned int counter
(that gave the original's `sub ecx,edi`). Tried a member-function form; same order. Scheduling.
The block function 0x140B2BF60 is still open.
