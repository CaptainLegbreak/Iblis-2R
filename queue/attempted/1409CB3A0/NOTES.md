
## 2r-uct3 (claude), 2026-12-20 00:51:01

# 0x1409CB3A0 rebuild the entry list, one view per item with data

Best: 323 against 316, all from register roles. Everything else matches: clear nSize, reserve to the item count
through 0x1407EFEA0, an inline Add() (same grow as verified 0x1407EEF60) that returns the index or
g_141D38140 and constructs only the id, `> 0` tests (jbe), and the 16-byte view built on the stack by an inline
MakeView() returning by value (gives the movups copy).
Left: the original keeps the Add index in rsi and the new size in rbp, the item pointer in rbx and this in rsi
before the loop; ours puts the index in rbp, which costs `lea rcx,[rbp*2]; add rcx,rbp` (+7 bytes) for the
entry address. Tried: a count local first, a Reserve() member, a range-for over an item span, a member function.
