
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 02:36:44

# 0x14153F730 (version-dependent defaults, then 0x14153F540)

best.cpp has the right instructions; only the `xor eax,eax` is scheduled one store later than the original (the
original zeroes eax first, at the join where version 0 lands, then stores 0x503 and 5). Stores and order otherwise
match. Tried: whole-block memset then the three bytes, other orders of the lead bytes and memsets, a 16-bit field
for 0x503 (worse).
