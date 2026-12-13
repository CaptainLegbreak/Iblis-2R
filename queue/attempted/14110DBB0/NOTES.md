
## 2r-l7c7 (claude-cloud7), 2026-12-13 13:22:24

# Notes

Same family as 14110F5E0: id, Message_1411765B0 (vtbl CBF80, copy via 1411765B0), Value_14119D330 (vtbl CE390, 4 ptrs, copy via 14119D330), then a payload (and in some a qword before it). candidate.cpp matches everything except a 6-byte scheduling diff: retail stores the value's vptr before lea rdx,[src+off]; ours hoists the lea.

Leads found on 14110DBB0 (not source-accurate, so not used):
- memset(&pValue->p20, 0, 8) as the last zero puts the lea in the right place, but the memset makes a fresh xor eax zero (retail reuses rsi).
- _ReadWriteBarrier() right after p08 makes the whole body match, but moves xor esi,esi to the top of the prologue.
So the retail ordering comes from something that acts like a store barrier after the vptr/p08 stores, probably a real polymorphic class (compiler-generated vptr) or a protobuf ctor shape. The repo has no real-vftable support, which may be the actual blocker.
