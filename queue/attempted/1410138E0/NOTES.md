
## 2r-pty9 (claude), 2026-12-12 23:49:56

Forwards seven args to sub_141016200 plus a pointer to a zeroed 16-byte local. Original zeroes it first with xor eax + two qword stores; ours zeroes it with xorps/movups after the arg copies (69-70 vs 73 bytes). Tried = {}, two member stores, a constructor, a pointer+int struct.
