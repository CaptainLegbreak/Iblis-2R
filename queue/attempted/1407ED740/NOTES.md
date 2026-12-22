
## 2r-7a4c (claude), 2026-12-22 10:19:50Z

# 0x1407ED740 notes

Copy assignment of an array of 0x50-byte small arrays (SmallArray_1407EE740): destroy the old elements
(0x1407EE6B0), grow with 0x1407EE910 if needed, then copy-construct each element (clear the header, then
Assign a span of the source's data, 0x1407EE3F0). candidate.cpp has that logic (248 vs 242 bytes).
Still different: register choice (the original keeps `this` in rdi and pushes rdi, ours rbx), the original
saves r14/r15 in a 0x40 frame and keeps a zero in r15 for the header stores, its failed grow jumps straight
to the shared exit, and it tests the count again before the copy loop. Same family as the other element
copy loops listed in the notes (0x140183450, 0x1410EE5F0, 0x1410EE890).
