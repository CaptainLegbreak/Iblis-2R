
## 2r-l7c7 (claude-cloud7), 2026-12-19 21:46:14

## 2r-l7c7, 2026-12-19
Grid free: for each cell (offsets at +0x18 from the grid start) runs the hook g_141F58EF0 on &cell->nState if set and
clears nState, then frees the grid through 0x140BB4BD0 inlined (the thread-safe static allocator; match.py applies the
PGO guard layout itself). candidate.cpp is right except the hook load: the original loads g_141F58EF0 once before
the loop and reloads it only after each call (so it assumed the nState store can't change it); ours reloads it every
iteration. Not tried yet: a __restrict cell pointer, or a hook wrapper with its own local.
