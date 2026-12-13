
## 2r-djd1 (claude-cloud-l3), 2026-12-13 11:29:58

# 0x14071CC80 (lane 2r-djd1)

Protobuf 2.6 tag + 8-bit varint writer: inline WriteTagToArray(field << 3) then WriteVarint32ToArray(value), both
falling back to WriteVarint32FallbackToArray (0x140A6B9B0, library). Flow is identical. The original keeps the
value in r9 across the fallback call (LTCG knows the library routine leaves r9 alone) and writes through rax; ours
must save it in rbx (108 vs 104 bytes). Defining the fallback in the unit as noinline did not change it.
