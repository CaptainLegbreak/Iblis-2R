
## 2r-cl07 (claude), 2026-12-21 03:50:33Z

0x140575CA0 (and its clone 0x140577C20 with release helper 0x140545710): erase entry nIndex of a 32-byte-entry vector
(begin +0x38, end +0x40) by moving the last entry into it: move-construct a temp from the last entry (+8/+0x10 nulled),
move-assign into the slot (release helper on the slot, then fields f18, p0, p10, p8), destroy the last slot, end -= 0x20,
destroy the temp. candidate.cpp is 181 vs 182: the original keeps the temp's +8/+0x10 values in registers and only
stores the temp's +0 and +0x18 before the first call; ours stores all four fields to the stack and reloads them.
