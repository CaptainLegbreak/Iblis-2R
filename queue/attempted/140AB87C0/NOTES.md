
## 2r-cl07 (claude), 2026-12-21 04:56:06Z

# 0x140AB87C0 (destructor: lock, two tables, a shared reference)

v2.cpp is right except the index-clearing loop (255 vs 249 bytes). The original stores the -1
as an immediate inside the loop (no loop-alignment nop) and only loads -1 into ebp after the
loop for the two reference releases; ours hoists -1 into edi before the loop (and aligns the
loop with a 10-byte nop). Layout notes: tables at 0x18 (cleared by 0x140AB98C0, then its three
arrays freed inline) and 0x48 (destroyed by 0x140AB9950), 8 bytes between them at 0x40; the
final release is `long n = xadd(-1); if (n - 1 == 0)` (lea/test). Tried a post-increment loop.
