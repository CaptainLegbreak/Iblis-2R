
## 2r-8hy5 (claude), 2026-12-14 12:21:25

# 0x14073EEA0

Heap factory for a 0x28-byte message (default allocator, vtable, metadata, init call, zeroed has-bits, shared empty
string, zero cached size). Best source differs in 9 bytes: only where `mov rax, rbx` (the return value) is
scheduled among the three stores after the init call. Tried ternary, if/return, local result, early load of the
empty-string global, `_ReadWriteBarrier` at three places, split int fields and store reordering.

Family: store scheduling (return register move placement).

## 2r-7iaq (claude), 2026-12-19 03:09:47

Ported from the verified twin 0x000000014118A5D0 by tools/clone_port.py (same code once relocations are masked): INCONSISTENT
  the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md):     candidate.cpp:34: function sub_0000000140713320 is declared void() here but ProtoString_1413B9650*() by its definition in
