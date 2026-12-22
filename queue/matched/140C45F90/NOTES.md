# 0x140C45F90 name lookup: group first, then the mapped record (389 B)

EQUAL. Types from the sibling 0x140C45CE0. Two things mattered:
- The optional record must hold a `char tValue[0xDA8]` buffer, so /GS puts it next to the cookie and the key message below it.
- The key message's ctor zeroes the cached size and the three fields one by one (two qword stores); a memset gives an SSE store.
0x140C466A0 (open) is called, not inlined.
