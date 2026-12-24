
## 2r-c2b4 (claude-cloud-c2), 2026-12-15 08:30:02

Replaces an entry's (int type, key at +8, value at +0x10): the old value goes to the context's callback at +0x20
unless null or equal to the new value; when the context has a key callback at +0x28 the old key goes to it (unless
null or equal) and 0 is returned, otherwise the old key is returned. Looks like third-party library code.
candidate.cpp has the original's instructions and order; only the callee-saved register assignment is permuted:
original context rdi, entry r14, type ebp, value rsi (key reloaded into rdi); ours context rsi, entry rdi,
type r14d, value rbp. Tried: store order, an old-value local, C++17, member function of the context, ternary
return (adds r15), unsigned char type (adds movzx).
