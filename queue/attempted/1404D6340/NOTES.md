
## 2r-lym7 (claude), 2026-12-12 22:59:54

# 0x1404D6340

Two empty short strings (the 0x1404D6310 string type, at 0x00 and 0x30) and 32 zeroed bytes at 0x58.
The original zeroes 0x58..0x78 with two movups *between* the two strings; ours puts the zeroing after the
second string (array member `aUnk58()`), or as four plain stores (four pointer members, or a tail struct with
default member initializers). Store order of the trailing block is the only difference.
