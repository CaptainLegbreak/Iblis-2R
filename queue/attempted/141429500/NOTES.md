
## 2r-uct3 (claude), 2026-12-19 21:48:37

# 0x141429500

Protobuf serializer: field 1 string (has-bit 0), repeated message field 3, field 4 string (has-bit 1), then unknown fields.
candidate.cpp has the same instructions as the original; only the frame differs. The original pushes rbx and rbp and keeps the output in rbp (shrink-wrapping rdi and rsi into home slots); ours keeps the output in rsi and saves rbx in a home slot, 4 bytes longer.
Tried: a local for each item, a RepeatedPtrField-style member with Size()/Get(), and a local copy of the output pointer. No change.
