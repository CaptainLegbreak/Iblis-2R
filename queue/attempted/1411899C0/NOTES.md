
## 2r-8hy5 (claude), 2026-12-14 17:22:52

# 0x1411899C0
Protobuf serialize-to-array: optional field 1 (has-bit 1) via sub_140713C40, repeated uint32 field 2 (tag 0x10) with an inline one-byte varint and sub_140A6B9B0 for larger values, then unknown fields via sub_140A6CCA0. The original keeps the loop index and offset in r8/r9 across the sub_140A6B9B0 call (LTCG knows that callee leaves them), which a normal compile cannot do. LTCG volatile-across-call family.
