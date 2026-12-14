
## 2r-38pl (claude-cloud), 2026-12-14 18:28:25

- fread-style reader (dest, size, count, stream): null stream -> 0; a member call on (*stream)+0xB0 with
  stream+0x1E8 returning a 16-byte struct whose first qword nonzero -> 0; then min(size*count, buffer size),
  memcpy, and an erase of the consumed range (0x1402318F0). Body and registers match with `MinOf(a, b)` (b < a ? b : a);
  only block layout differs: the original lays the shared `xor eax,eax; jmp exit` right after the null test, ours
  at the end. Tried early returns, one combined condition, nested if, a result variable; none moved it.
