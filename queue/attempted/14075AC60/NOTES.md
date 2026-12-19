
## 2r-5d28 (claude), 2026-12-19 22:51:22

Protobuf ByteSizeLong-style size of a message with an int32 field (0x28, has bit 0), an int64 field (0x18, bit 1, VarintSize64) and a string (0x20, bit 2), plus unknown fields; it stores the cached size at 0x14 and returns total + Varint(total). best.cpp has the same logic.

Blocker: LTCG interprocedural register allocation. The original keeps the running total in r8d, the object in r10, the constants 1 and 2 in r11d/r9d and the flags in edx across the calls to 0x140A6BCC0 and 0x140A6CFB0, all volatile registers, with only sub rsp,0x28. A single unit has to keep them in rbx/rsi/rdi/r12/r14/r15, so ours is 318 bytes against 305. Same class as the r10/r11-across-a-call notes in docs/MATCHING_LESSONS.md.
