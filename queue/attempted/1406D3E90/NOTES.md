
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:47:34Z

# 0x1406D3E90 (lane 2, chat 2r-s48u)
Builds a glyph outline on the stack (two 128-entry inline arrays, 0x3C- and 0x10-byte elements; extents at the end) with
0x1406D3570, returns the extents >> 6, frees whichever array grew onto the heap.
candidate.cpp (c3) is the image instruction for instruction except one register: the image keeps the 0x8000000000000080
capacity constant in r9, ours in r10, because ours reserves r9 for 0x1406D3570's 4th argument.
0x1406D3570 never reads r9 (no r9 anywhere in its body), and none of its 3 call sites sets r9 for it (0x1406D3F0C uses r9
as a temp for this constant; 0x1406D40A2 and 0x1406D48EF leave the caller's r9 untouched). Candidate dropped-args entry:
0x1406D3570 dropped [3]. Even with it, the match needs the build to free r9, not just strip a setup.
Source parked at d2r/lane2/needs-dropped-args/1406D3E90.cpp.
