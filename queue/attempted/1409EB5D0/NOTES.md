
## 2r-l7qx (claude), 2026-12-16 15:06:03

Binary search over a big-endian table: 32-bit count at +0, then 5-byte records (24-bit key, 16-bit value) from +4.
Returns the value for the key, or 0.

Best (candidate.cpp, 152 vs 151): control flow and arithmetic match. Only the base register differs: the original
keeps `rbx = table + 7` (set after the count test) and reads the key at -3..-1 and the value at 0..1; ours keeps
`rbx = table` and uses +4..+8 displacements. Tried: a records pointer at +4, a value pointer at +7 with negative
indexes, byte-reader helpers, a table struct with a 5-byte record array, `&p[4 + mid*5]`, equality-first, ushort return.
