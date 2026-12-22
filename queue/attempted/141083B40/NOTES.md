
## 2r-7a4c (claude), 2026-12-22 06:57:54Z

# 0x141083B40 (copy a key, then bind the record for a second key into a slot of the first key's table)

candidate.cpp is 295 vs 294 with every block in place: the program checks (ctx+0x98, +0x10, index < +0x38->+0x68),
the key copy, two inlined searches over 24-byte records (active byte, kind == g_141EBB228 / g_141EBB22C, key at
+0x0C), the table's used count, the slot bound check and the four slot stores (data pointer = source + 0x10, then the
source's three counts). Left: register choice (the image keeps ctx in r11 and the record count in r10, and uses
its zero register r9 as the second loop's index) and the loop-alignment nop.
