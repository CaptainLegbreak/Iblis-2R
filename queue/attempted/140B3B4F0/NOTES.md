
## 2r-7a4c (claude), 2026-12-22 10:55:23Z

# 0x140B3B4F0 notes

Binds a required table column by name (g_141777FA0: name, flags at +0x38 with bit 0 = optional): each header
column (24 bytes, name at +0, index at +0x10) gets 0 when its name matches and -1 otherwise; when none matched
and the column is not optional, logs "Required column is missing: %s" (category "tact", level 4) and returns
false. candidate.cpp has the logic and the inline compare; 213 vs 218 bytes.
Still different: register assignment and saves: the original keeps the found flag in al, the header in rbx
(saved in its home slot) and the column pointer in rdi (saved in a frame slot, shrink-wrapped to the loop);
ours pushes rbx and keeps the flag in bl.
