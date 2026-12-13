
## 2r-5d28 (claude), 2026-12-13 00:54:51

CRC32 step over a byte buffer with the table at 0x1415E55D0: the seed byte is folded in first (crc = table[~seed & 0xFF] ^ 0xFFFFFF), then nLength - 4 more bytes, result inverted.
Closest candidate is 3 bytes short. Prologue matches when the loop body uses a separate nPrev local; the inner loop then differs only in register use:
the original copies crc to ecx, xors the byte with rcx, shifts that same ecx right by 8, loads table[(uchar)x] into eax and xors ecx in.
Ours either keeps a second copy for the shift (mov r8d,eax) or xors the table entry straight into eax.
Tried: & 0xFF vs (unsigned char) index, operand orders, (int)/(unsigned) casts on the byte or crc, 64-bit index locals, while/for/indexed loops, split shift/xor statements.
