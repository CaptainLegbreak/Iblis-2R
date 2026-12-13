
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 10:32:14

# 0x140556AB0 sparse handle lookup (page = (h>>8)&0xFFF, slot = h&0xFF, item = 16 B at store+0x38)

The original reads the slot dword twice (`lea rdx,[rax*4]`, then `[rdx+rcx]` for the 0xFFFFF test and again for
the index), so the two reads are not merged. best.cpp makes the slot array volatile (106 B vs 108): ours folds the
address into `lea rdx,[rcx+rax*4]` instead of keeping the byte offset. Plain, bitfield, union and
__iso_volatile_load32 forms all merge or fold the same way. Sibling 0x140558730 (0x68-byte items) is identical.
Same shape as the matched 0x1408B7750 check.
