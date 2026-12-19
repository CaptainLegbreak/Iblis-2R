
## 2r-uct3 (claude), 2026-12-19 21:56:07

# 0x1413C38A0

Protobuf serializer: optional string field 1, then a repeated message field (tag byte, cached size, SerializeWithCachedSizes per entry), then unknown fields.
candidate.cpp produces the same body; only the prologue differs. The original pushes rbx, rbp and rsi and saves rdi and r14 in the r8/r9 home slots; ours saves rbx and rbp in home slots and pushes only rsi (8 bytes shorter overall).
Same frame shape as 0x141429500 (released with notes). Probably a build-side prologue choice rather than the source.
