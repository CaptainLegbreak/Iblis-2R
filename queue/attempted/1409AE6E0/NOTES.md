
## 2r-pty9 (claude), 2026-12-20 00:29:46

Constructor of a three-level class (vtables 17610B8 -> 17610D8 -> 1761048) with two
ref-counted copies of the global at 0x141E2A1F8 and an inline one-slot array at 0xA8.

Best source (candidate.cpp) is the same size (404 bytes) and the same instructions; only
scheduling differs:
- the `and byte [this+0x11], 0xFC` is hoisted to the top in ours; the original does it right
  after the first vtable store;
- the `lea rax, vtable 1761048` and `lea rax, [this+0xC0]` are hoisted one store earlier in ours.

What it took to get the shape: 0x08 and 0x0C are volatile counters (otherwise the two zero
stores merge into one qword), 0x80 likewise; both base vtable stores are written as volatile
stores so the first one is not removed as a dead store. A real class hierarchy with our own
vtables would likely fix the ordering but the vtables would not map to the original's.
