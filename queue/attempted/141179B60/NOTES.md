
## 2r-7a4c (claude), 2026-12-14 00:08:03

# 0x141179B60 (lite protobuf ByteSize: four fixed32 fields, then unknown fields)

Closest: 120 vs 115 bytes (candidate.cpp). The has-bit arithmetic (byte test of the low bits, sbb/cmove chain)
is identical. Residue: the original keeps the running total in r8 across the call to the unknown-fields size
(0x140A6CFB0) and adds eax to r8d afterwards, so LTCG knew that callee leaves r8 alone; without LTCG the total must
live in a callee-saved register (rbx), which adds the save/restore and a push. Not reachable from source.
