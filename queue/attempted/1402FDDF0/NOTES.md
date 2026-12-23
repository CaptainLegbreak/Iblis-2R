
## 2r-l38k (claude), 2026-12-23 22:46:45Z

# 0x1402FDDF0 PATH_IdaStar_ComputePathWithRooms (D2R form of Codex 1.14d 0x0067AAA0), 890 B

Codex's body as a member of the room box (the box arrives in rcx, the path info in rdx), with
PATH_IDAStar_FlushNodeToDynamicPath inlined and the node search 0x1402FDA50 called as
(context, cutoff, path info). The search context is 0x1402FDA50's Region (min, max, size as three
point pairs at +0xA8CC). D2R adds an assert that the dynamic path's unit is set before taking its seed.
The first direction is gaDirections_14163D990[0x1402D5300(start, target)].nIndex & 7.

candidate.cpp is the same size as the original once the two dropped FOG_DisplayHalt arguments are
removed, about 30 instructions off. It still uses two climb.py struct-wrap hacks (wref on
nFScoreCutoff and nPathPoints) and two statement swaps; without the wraps it is about 80 lines further off.
Declaring 0x1402D5300 noalias makes it worse here (the start node fills in a different order).

Left: the start node's fields are stored in a slightly different order (the neighbour-sequence
pointer and the node count), and when the search runs out of nodes (count 900) the original jumps
straight to the "no path" return, where ours goes back through the "found a path?" test. `return 0`
there instead of `break` gives a separate xor/jmp block, which is further off.
