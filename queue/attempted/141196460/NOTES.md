
## 2r-8hpw (claude), 2026-12-19 22:19:52

# 0x141196460: protobuf message size as a length-delimited field (ByteSizeLong inlined)

Fields: has-bits +0x10, cached size +0x14, uint32 +0x18 (bit 0), uint32 +0x1C (bit 1), uint32 +0x28 (bit 2),
uint64 +0x20 (bit 3, through VarintSize64 0x140A6BCC0), unknown fields +8 (Size 0x140A6CFB0). Returns
total + VarintSize32(total) after caching total. candidate.cpp has the logic and order right.

Blocked on IPRA: the original keeps pMessage in r10, the total in r8 and the constants 1 and 2 in r11 and r9
across the calls to the two protobuf (middleware) functions, which LTCG knew leave r8 to r11 alone. Ours has to
save them in callee-saved registers (8 bytes longer). The callees are middleware with large bodies, so the
static-noinline trick (callee defined in the unit, compared at its address) is not available.
