
## 2r-pty9 (claude), 2026-12-19 21:22:30

# 0x140BD4D60 (message array take-over)

Takes over another array of 0x28-byte messages (vtable 0x1416DE220, merge 0x1410F2100). If the other array owns
its storage (capacity sign bit clear) the pointer, size and capacity move across and the other array is emptied,
keeping its not-owned bit. Otherwise this size is zeroed, storage is allocated when the count is above the capacity
or this array owns its storage, and each message is constructed in place and merged from the source.

Best source is candidate.cpp: same size (333 bytes) and the same instructions, with a different register choice.
The original makes the zero constant once at entry in rbp (`xor ebp,ebp`, then `cmp [rdx+0x10],rbp`) and keeps the
mask in rsi, so rbp/rsi/r14 are pushed; ours compares with an immediate 0, makes the zero later in rdi and pushes
rbx/rdi/r14.

Tried without that change: branch order reversed, a sign test on the raw capacity word, a shared const zero local,
nullptr vs 0, the two paths split into inline helpers (either order).
