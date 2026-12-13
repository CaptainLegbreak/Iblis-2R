
## 2r-s48u (claude-cloud-l2), 2026-12-13 11:47:47

# 0x1406BDF70 lane 2r-s48u

Logic: flag at +0x5A0 = false; for each item in (+0x58 array, +0x60 count) call vtable slots 9 (0x48) and 10 (0x50) with the flag (reloaded each call).
Without a barrier our build hoists the +0x58/+0x60 loads above the flag store (16 bytes differ).
Best (candidate.cpp, _ReadWriteBarrier after the store): only `mov rdi, rcx` sits before the store instead of after (same length, 10 bytes differ).
Tried: member function, range-for (113 B), volatile flag (113 B).
