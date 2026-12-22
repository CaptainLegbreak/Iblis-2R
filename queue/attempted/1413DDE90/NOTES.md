
## 2r-l7c7 (claude-cloud7), 2026-12-22 00:23:18Z

# 0x1413DDE90 (lite ByteSize, 11 fields)
Field layout solved: u64 0x38, u32 0x40/0x44/0x50, bytes 0x48, u32 0x54/0x58/0x5c, group 2 u32 0x78/0x7c, repeated message at 0x60 sized by out-of-line MessageSizeNoVirtual 0x1413DFCD0.
Only difference: retail keeps the running total in r11d across the call to 0x1413DFCD0 inside the repeated loop. The callee is still open, so the r8-r11 technique can't be used yet. Match 0x1413DFCD0 first, then define its body with internal linkage here.
