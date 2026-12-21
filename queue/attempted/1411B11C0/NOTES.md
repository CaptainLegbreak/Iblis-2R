
## 2r-8hy5 (claude), 2026-12-21 03:40:43Z

# 1411B11C0 — protobuf SerializeWithCachedSizes: optional string (1), packed repeated uint64 (2), unknown fields

Best: candidate.cpp, 9 bytes off. Every instruction matches except the frame: the original reserves 0x30
(rdi/rsi saved into the local area at rsp+0x20/0x28, rbx at rsp+0x50) where ours reserves 0x20. Something in
the original source owned a 16-byte local that was optimised away (maybe the atomic cached-size load or a
WriteTag helper). Tried a value reference in the loop and a hoisted has-bits local.
