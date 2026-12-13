
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 13:40:34

Protobuf serialize of field 2 (sub-message, same message as verified 141214B90), then unknown fields (tail call 140A6CCA0).
Ours 134 vs 122: the original keeps the sub-message pointer in r8 across the call to the varint slow path 140A6B9B0
(LTCG knows that helper leaves r8 alone), so it needs no callee-saved register. Cross-call register use; set aside.
best.cpp has the right shape (cached size at +0x14, 1-byte fast path, 141183A20 serialize).
