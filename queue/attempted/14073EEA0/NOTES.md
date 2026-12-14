
## 2r-8hy5 (claude), 2026-12-14 12:21:25

# 0x14073EEA0

Heap factory for a 0x28-byte message (default allocator, vtable, metadata, init call, zeroed has-bits, shared empty
string, zero cached size). Best source differs in 9 bytes: only where `mov rax, rbx` (the return value) is
scheduled among the three stores after the init call. Tried ternary, if/return, local result, early load of the
empty-string global, `_ReadWriteBarrier` at three places, split int fields and store reordering.

Family: store scheduling (return register move placement).
