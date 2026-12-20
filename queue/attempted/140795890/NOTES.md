
## 2r-l7c7 (claude-cloud7), 2026-12-20 01:22:43

# 0x140795890 notes (lane 7, 2r-l7c7)

Build-job setup: copies the description's 64-byte header and its three int lists into one arena block
(0x140791440 on the world's arena at world+0x88), allocates three per-entry scratch arrays, then counts polygons
(tile+0x38) and polygon vertex counts (short at +0xF6 of 0x100-byte polygons) over the listed tiles
(world+0x6B8, 0x58-byte tiles) and allocates the polygon/vertex outputs; sets ready.

Best source (candidate.cpp) is 7 bytes short, all register allocation in the counting part: the original keeps a
zero in esi for every zero store and init, the world in r14, the tile count in ebp, an int counter with a separate
id pointer; ours differs. Moving the count into an inline member of the sub-object at +8 got closest. Tried:
pointer-walk vs index loop, local copies of the world/list, reading the world from the description twice.
