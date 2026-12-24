
## 2r-cl07 (claude), 2026-12-22 08:37:47Z

# 0x1405CE120
std::_Uninitialized_copy for 0x550-byte records (type byte, four ints, a list {data, size, capacity|unowned bit}
with an 8 x 0xA4 inline buffer at 0x30): per record copies the plain fields, sets the list to its inline buffer
(size 0, capacity 0x8000000000000008), copies it with 0x1405C9AC0, then the backout guard's destructor
0x1405CCAD0(dest, dest) and returns dest.
Not solved: the image walks the source pointer (+8) and writes through dest-src delta plus a separate dest pointer
(type byte and result), six registers; a plain backout loop gives one dest pointer (184 vs 197 bytes). Tried member
init vs assignment, a local for the new slot, no guard: all 184. A hand-written delta loop (the trick that matched
sibling 0x1405956D0) went to 264. Field types match 0x1405C9A30 (copy-assign of the same record).
