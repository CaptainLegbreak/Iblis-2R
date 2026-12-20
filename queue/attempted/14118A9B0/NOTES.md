
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 00:09:13

# 0x14118A9B0 notes (lane 4)

best.cpp has the logic. The original keeps the running total in r8d across the call to sub_140A6CFB0 (a volatile
register): LTCG knew that callee leaves r8 alone, which a standalone unit cannot reproduce (MATCHING_LESSONS: values
kept in r10/r11 across a call, park). Ours saves rbx/rdi and keeps the total in ebx, 5 bytes longer.
