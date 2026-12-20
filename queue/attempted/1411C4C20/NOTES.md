
## 2r-8hpw (claude), 2026-12-20 00:43:37

# 0x1411C4C20

Protobuf-lite ByteSizeLong of a one-of value message (kind at +0x20, 1..6, jump table; payload at +0x18): 2 bytes,
9 bytes, a string (1 + VarintSize32(size) + size), or 1 + VarintSize64(+0x18) through 0x140A6BCC0; then the unknown
fields (0x140A6CFB0), caches the size at +0x14 and returns total + VarintSize32(total). The case-to-size mapping in
candidate.cpp is a guess; read it from the jump table at 0x1411C4D34.

Same blocker as 0x1407189B0: the original keeps r8 (total), r10 (this), r9/r11 (constants 2 and 1) live across the
calls to the runtime-classed 0x140A6BCC0 and 0x140A6CFB0 (LTCG register knowledge). A standalone unit cannot.
