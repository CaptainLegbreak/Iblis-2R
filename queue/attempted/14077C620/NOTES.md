
## 2r-7a4c (claude), 2026-12-22 10:19:50Z

# 0x14077C620 notes

Copy assignment of an array of 0x50-byte small arrays (SmallArray_14077D620): destroy the old elements
(0x14077D590), grow with 0x14077D7F0 if needed, then copy-construct each element (clear the header, then
Assign a span of the source's data, 0x14077D2D0). candidate.cpp has that logic (248 vs 242 bytes).
Still different: register choice (the original keeps `this` in rdi and pushes rdi, ours rbx), the original
saves r14/r15 in a 0x40 frame and keeps a zero in r15 for the header stores, its failed grow jumps straight
to the shared exit, and it tests the count again before the copy loop. Same family as the other element
copy loops listed in the notes (0x14014EAF0, 0x14106A310, 0x14106A5B0).
