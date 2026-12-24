
## 2r-8hy5 (claude), 2026-12-21 05:56:00Z

# 140F55E80 — keyed byte lookup into a strided int array

Keys {range, offset} (strided), ranges {start, count} at +0x40 / count +0x48, bytes at +0x18
(inline at +0x20 while the size word is not negative, else a pointer; size = low 30 bits);
value = byte[start + offset] or byte[size] when the offset is out of range, clamped range
index. Logic right (185 vs 199). The original reads the size word twice (sign test, then
the masked size), keeps the size in rbx and the ranges in rsi, and its clamp is
`last >= key ? key : last` via cmovae; ours merges the loads. Tried a bitfield size.
