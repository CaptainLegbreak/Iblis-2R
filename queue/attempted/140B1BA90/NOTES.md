
## 2r-38pl (claude-cloud), 2026-12-14 14:54:18

# 0x140B1BA90

- Pointer-array reserve: if nNeeded > capacity, new = max(max(cap + cap/2, nNeeded), 8), Allocate(new*8, 8) via the
  array's allocator (slot 0x08), memcpy the nSize entries (size read as a 64-bit count: `mov r8d,[+0x10]; test r8,r8;
  lea r8,[r8*8]`), Free the old block (slot 0x20), store data and capacity.
- Close but not equal: the original computes the new capacity in r9d and copies it to esi just before the Allocate
  call, with the new block in rdi; every form here keeps the capacity in edi (or r8d) and the block in rsi. Tried plain
  ifs, a Grow helper, a Reserve helper, ref-taking max helpers in both argument orders, a copy variable, store order.
  The ref-max form (best.cpp) gets the `mov ecx,[rcx+0x14]` load right.
