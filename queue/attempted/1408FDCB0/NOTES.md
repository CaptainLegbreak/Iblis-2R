
## 2r-pty9 (claude), 2026-12-20 00:44:14

# 0x1408FDCB0 array move-or-copy (0xD0-byte elements)

Best source (candidate.cpp) is 428 bytes against 429. The instruction sequence matches; only the register
assignment differs: the original keeps self in rsi, the 0x7FFF... mask in r14, begin in rbx, end in rdi and the
count in rbp. Ours puts self in rbx, the mask in rbp, begin in rdi, end in r14 and the count in rsi, which
changes the save slots and one encoding length.

Things that are already right: the redundant flag clear on self before the field copies (self and other may
alias), the allocate call through a local function pointer (gives the mov r9 / call r9 form).

Tried without fixing the registers: copy branch first, if/else instead of early return, while loop, separate
loop pointer, reading the capacity into a local, member function form, a forced-inline range helper.
