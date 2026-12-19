
## 2r-8hpw (claude), 2026-12-19 22:41:15

# 0x1405EA960: push_back of a 120-byte record onto a global blz::vector

best.cpp is 20 bytes off, all one register swap: the original keeps the data pointer (old, then new) in rsi and the
self-insertion index in rbp; ours swaps them. Everything else matches.

What it took to get here:
- `// iblis: std:c++17`: the allocator call loads the vtable slot before setting up rcx/r8 only under C++17.
- The free test is `test rax, rax; js` (capacity word >= 0): a union of the {nCapacity:63, bInline:1} bitfield with a
  signed `nCapacityWord`, tested `nCapacityWord >= 0`. `!bInline`, `bInline == 0` and a signed 1-bit field give `bt`.
- PushBack/Reserve/CopyRange shaped like the verified 0x140A60560 (index taken before the reserve, reserve to
  capacity + 1, copy from the new data when the value lies inside the vector).
Tried without change: `nSize > nIndex`. Worse: reserve(nSize + 1) with `pData + nSize`.
