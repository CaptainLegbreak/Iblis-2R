
## 2r-5d28 (claude), 2026-12-19 23:39:11

# 1400657C0: resize of the 0x90-byte table array

best.cpp is the same size as the original (577 bytes); 39 diff lines remain.

- The new elements must be value-initialized (`new (p) Table()` with default member initializers and no user constructor). That gives the pointer loop, the per-iteration `xor edx,edx` store at +0x88 and separate quadword zero stores. A user constructor that clears an array merges into xmm stores.
- Remaining 1: the shrink branch swaps rsi and rbp (ours keeps the first element in rbp, the original keeps the old end there) and addresses through rdi instead of rcx. Argument order, helper erase, a local count and branch order did not change it.
- Remaining 2: in the construct loop our vtable store comes before the +0x88 store; the original stores +0x88 first. A base class setting the vtable and an extra int at +0x8C did not help.
