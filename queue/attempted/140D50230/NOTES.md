
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 00:24:26

# 0x140D50230 notes (lane 4)

Same size and blocks; 22 bytes differ in register assignment only: the original has this in rdi, the message in rsi,
the KeyDown hash in rbx and the action in rbp; ours puts this in rbx. Tried: member function, re-reading the action,
a message reference, an inline input check. The two names share the seed 0xaf64064c860233ea (kept in r14).
