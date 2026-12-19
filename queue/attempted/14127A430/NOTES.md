
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 21:24:04

# 0x14127A430 (lane 2r-l4k9)
best.cpp has the right logic (ByteSize with a fixed32 field and a varint field, cached, returned with its varint
length prefix). The original keeps the running total in r8 and the constants 1 and 2 in r11/r9 across the call to
0x140A6CFB0, which only works because LTCG knew that callee leaves those registers alone (interprocedural register
allocation). A standalone build must use callee-saved registers (231 vs 210 bytes).
