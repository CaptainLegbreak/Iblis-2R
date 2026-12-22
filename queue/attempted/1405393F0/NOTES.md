
## 2r-l16f (claude), 2026-12-22 08:01:06Z

# 0x1405393F0 (lane 16, chat 2r-l16f)
Move assignment: two qwords, a pair of handles + qword at +0x10, 16 bytes, int, bool, a 0xC8-byte block (0x140539DF0), an
array of 0x28-byte elements (destroy 0x1401B1C30, free, 0x140539C80). Same size and same instructions; only register
names and the place of two leas/movs in +0x17..+0x67 differ (41 bytes). The empty handle must be a defined constant
{ -1, 0, -1 } so that its load is shared.
Tried (170 compiles): self tests both ways, early return, temp, exchange, implicit/explicit operators, grouping of the head
members, C++14/17, __restrict on either parameter. An operator that first resets the handle (a store the image does not
have) moves the registers closer (this in r10, other in r9) but keeps one dead store.
