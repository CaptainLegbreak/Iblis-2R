
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 23:06:11

# 0x140983AB0 notes (lane 2r-l4k9)

A lambda body (captures: the chart at +8 and two index pointers at +0x10 and +0x18) that copies the chart's 0x80-byte settings (0x1409839B0's layout) into the caller's copy, then sets the selection and two axes from the chosen series (range and count at +0x18 of each 0x28-byte series). Indices are unsigned.
best.cpp matches but for the eight stores: the original uses movaps stores with movups loads; ours gives movups for both, even with _mm_store_ps or a union of __m128.
