
## 2r-5d28 (claude), 2026-12-19 22:51:49

Protobuf size of a message with two 4-byte fixed fields (has bits 0 and 1, 5 bytes each with the tag) and two strings at 0x20 and 0x28 (bits 2 and 3), plus unknown fields; stores the cached size at 0x14 and returns total + Varint(total). best.cpp has the same logic.

Blocker: LTCG interprocedural register allocation. The original keeps the total in r8d, the object in r11 and the constant 2 in r9d across the call to 0x140A6CFB0 (volatile registers), saving only rbx. A single unit must keep them in non-volatile registers, so the prologue and register choice differ (ours 320 bytes, original 322). Same class as 14075AC60 and the r10/r11 notes in docs/MATCHING_LESSONS.md.
