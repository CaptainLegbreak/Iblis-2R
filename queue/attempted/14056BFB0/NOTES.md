
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 11:15:02

# 0x14056BFB0 (lane 4)

Handle lookup in a paged pool (pool from sub_140595610): page = (h >> 8) & 0xFFF, bounds-checked against the page
vector at +0x08/+0x10; slot = page[h & 0xFF]; a slot whose low 20 bits are all set is free (null); otherwise returns
pool->entries(+0x38) + slot * 0xD8.

Same shape as 0x140556AB0 and 0x140558730 (released earlier): the original reads the slot dword twice (once for the
free test, again for the multiply) and keeps the byte offset in rdx; ours reads it once (7 bytes shorter). Tried a
pointer local, the repeated subscript, a byte index local, pointer arithmetic, and a bitfield union read as bits
then as a whole. None keep the second load.
