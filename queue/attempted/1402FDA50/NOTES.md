
## 2r-l38k (claude), 2026-12-23 21:59:04Z

# 0x1402FDA50 PATH_IDAStar_VisitNodes (D2R form of Codex 1.14d 0x0067A740)

Best source: candidate.cpp, about 30 instructions from equal (878 bytes against 916). Everything up to the
node visit, the heuristic, the new-node setup and the direction roll is instruction for instruction the image's.

What got it this close, in order:
- `__declspec(noalias)` on sub_1402D5300 (non-original). The link knew it touches no memory: the image loads the
  node's parent into r13 before that call and keeps the heuristic in bp across it.
- The D2MOO shape (two bool flags, one next-node call at the bottom) and the call written inside the
  PATH_GetNeighborsSequence arguments; the sequence pointer as `&seq[0][(unsigned)(8 * (n - dir)) & 0x38]`.
- Node stores in the order step, distance, heuristic, fscore.
- The heuristic in shorts: `short max = dx > dy ? dx : dy; short min = ...; return 2 * max + min;`
- The data index as `aCoordData + stride * (Y + yOff) + (xOff + X)` (two sign extensions).
- `const unsigned nNewDistance = nNewDistanceFromStart;` for the best-distance test and store.
- `// iblis: std:c++17` (contrib/climb.py found it: 44.5 -> 30.5).

What is left:
1. The image keeps two copies of the next-node call: one for the collision path (with the `= 1` store scheduled
   between its argument moves) and one shared by the distance and f-score failures. Ours merges all three into one.
   Separate `continue` paths, the Codex nesting, the flag form and a barrier after the store all merge. This looks
   like profile-guided layout; tools/pgodiag.py may show it.
2. The iteration count and the neighbor coordinates swap stack slots (image: count at the r8 home, coordinates at
   the r9 home). With separate `continue` paths the slots come out right but r12 and r13 swap (path info / zero).
