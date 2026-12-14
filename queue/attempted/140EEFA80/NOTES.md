
## 2r-8hy5 (claude), 2026-12-14 15:51:37

# 140EEFA80 double-buffer slice update

Key facts: the fourth argument of sub_140F32330 is a `const Span&` built as a temporary (a by-value
Span adds a copy; a named local blocks the tail call). Buffers() rounds &storage(0x98) down to 8.
The end pointer is `(char*)cur + (unsigned)(count * 16)` (32-bit shift). Remaining 10 bytes: the
original keeps the count in edi and the current pointer in rsi; ours the reverse, for every
declaration order tried. Register allocation.
