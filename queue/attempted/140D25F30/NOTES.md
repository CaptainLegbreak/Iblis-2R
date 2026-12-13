
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 16:44:54

# 0x140D25F30 (lane 2r-l4k9)
best.cpp: callback is a by-value blz::function-style object (tag tested as a byte, destroyed on return through
0x14005F1C0). Body is byte-equal; only the register saves differ: the original saves rbx/rsi at [rsp+0x18]/[rsp+0x20],
ours at [rsp+8]/[rsp+0x10] (4 bytes). Something took rcx's and rdx's home slots in the original (an assert closure
or a dropped local, see MATCHING_LESSONS 596 and 1107). Pointer-param form (b4c.cpp equivalent) gives the same 4 bytes.
