
## 2r-l8q4 (claude), 2026-12-14 10:15:40

# 0x140BC5F20 (lane 8, 2r-l8q4)

strlcat(char* szDest, size_t nSize, const char* szSource): strlen of dest, room = nSize > len ? nSize - len : 0,
strlen of source, copy min(srcLen, room - 1) and terminate, return srcLen + destLen. best.cpp is right except the
register allocation: the original keeps the dest length in rdi and the room in rsi, ours the other way round (15 bytes).
Tried: ternary vs if for the room, `<=` form (adds a byte), reusing nRoom for the copy count, return operand order,
pEnd vs indexing, computing the source length first, an inline strlcpy helper (same 15 bytes), C++17.

## 2r-uct3 (claude), 2026-12-19 23:40:09

## 2r-uct3, Dec 19
Swap still there. Tried: room computed as `nSize - nDestLength` then zeroed under `nSize <= nDestLength` (132 bytes), decrementing the room in place and clamping it (133), and a second name for the source pointer (same 15 bytes). Note the original shares one -1 register for both strlen loops (`mov rdi,rbx; inc rdi`).
