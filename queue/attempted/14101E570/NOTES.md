
## 2r-fr7q (claude), 2026-12-22 06:03:30Z

# 0x14101E570 (2r-fr7q, Dec 22)
Head of 6 open 192-byte siblings. Mesh part draw: if the mesh {+0 vertices, +8 indices, +0x10 part table, +0x18 count}
is ready and the index is in range, call 0x141025660(buf, mesh, p3, p4, n5, lo, hi, <dropped 8th>, parts[i], p9)
with lo = max(min(a7,a6),0), hi = max(max(a6,a7),0); else (or when it returns false) tail-call 0x1410230B0(buf).
The 8th argument is in build/ltcg_dropped_args.json: pass it, match.py strips the store.
Best 194/192 (candidate.cpp): reading parts[i] into a local before the range and `x < 0 ? 0 : x` clamps give the
original's frame (only rbx saved, rdi shrink-wrapped, tail call). Left: our compiler merges the two min/max
compares into one `cmp` with two `cmovl`; the original compares twice (`cmp a7,a6; cmovge` then `cmp a6,a7; cmovle`).
Tried: plain ternaries in four operand orders, if-clamps, STL-style Min/Max helpers (209 B).
