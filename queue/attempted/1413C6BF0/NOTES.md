
## 2r-8hy5 (claude), 2026-12-14 19:26:32

# 1413C6BF0
Protobuf-style SerializeWithCachedSizes for repeated message field 1 (array 0x38, count 0x40): tag 10, cached size
(vtbl+0x58), body (vtbl+0x48), then unknown fields (tail call sub_140A6B840). Body instructions all match in order.
Differences are register allocation only: the original pushes rbp/rsi/rdi and keeps `this` in rdi and the element in
rbx (shrink-wrapped rbx/r14 saves at +0x50/+0x58); ours keeps `this` in rbx and the element in rdi with mov-saves,
which also shifts the loop alignment padding. Register allocation; best.cpp kept.
Also tried: an inline per-element writer and a member-function form; same allocation (152 bytes).
