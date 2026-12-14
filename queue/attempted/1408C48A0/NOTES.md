
## 2r-8hy5 (claude), 2026-12-14 12:37:12

# 0x1408C48A0

Uninitialized copy of 0xC0-byte entries (payload copied by 0x1402A5050, then the flag byte at 0xB8). The original
addresses the flag through two pointer deltas (dest - src + 0xB8 and src - dest); the source reproduces that with
explicit deltas. Best source differs in 4 bytes: the flag's address lands in rcx and the byte in eax in ours, but
in rdx and ecx in the original. Tried reordering the increments, a local for the byte, bool, and a byte-pointer
form.

Family: register allocation (temporary register choice).
