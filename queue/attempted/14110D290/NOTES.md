
## 2r-l7c7 (claude-cloud7), 2026-12-13 13:23:09

# Notes

Same family as 14110F5E0: id, Message_1411765B0 (vtbl CBF80, copy via 1411765B0), Value_14119D330 (vtbl CE390, 4 ptrs, copy via 14119D330), then a payload (and in some a qword before it). candidate.cpp matches everything except a 6-byte scheduling diff: retail stores the value's vptr before lea rdx,[src+off]; ours hoists the lea.

Leads found on 14110DBB0 (not source-accurate, so not used):
- memset(&pValue->p20, 0, 8) as the last zero puts the lea in the right place, but the memset makes a fresh xor eax zero (retail reuses rsi).
- _ReadWriteBarrier() right after p08 makes the whole body match, but moves xor esi,esi to the top of the prologue.
So the retail ordering comes from something that acts like a store barrier after the vptr/p08 stores, probably a real polymorphic class (compiler-generated vptr) or a protobuf ctor shape. The repo has no real-vftable support, which may be the actual blocker.

## 2r-6yyw (claude), 2026-12-22 04:12:44Z

# Held-value store order (2r-6yyw, Dec 22)

0x14110F5E0, 0x14110F390, 0x14110F4C0, 0x14110FA70, 0x14110FBA0, 0x1410E8EB0 and 0x1410E8CB0 matched by writing the
held value's first field before its vtable with `_ReadWriteBarrier()` right after the vtable store, plus registry
names (MergeFrom(const&), internal_metadata, has_bits, f_18). Here (the pThis/pWhere form) the barrier fixes the middle
but moves the zero register: ours `xor esi,esi` first, original `mov rbx,rcx; lea rax; mov [rdx],rax; xor esi,esi`.
Same open problem as 0x1410F9C50 / 0x1410F9D70.
