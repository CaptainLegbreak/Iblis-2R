
## 2r-8hy5 (claude), 2026-12-14 11:02:57

# 0x1407185E0
Protobuf size-with-length: 5 bytes for field 1 when its has-bit is set, plus unknown fields (sub_0000000140A6CFB0),
cached at 0x14, returned plus the varint length (140AA87A0 VarintSize form). Logic matches. The original keeps the
running size in r8d and the message in r9 across the call to sub_0000000140A6CFB0 (LTCG knows that callee leaves
them alone); ours must use saved rbx/rdi. LTCG register knowledge, released on sight.
