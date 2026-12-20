
## 2r-8hy5 (claude), 2026-12-20 23:48:46

# 14065AD90 Deque free (2r-8hy5)
Deque of 40-byte entries, 8 per block: map at 0, map size at 8, offset 0x10, count 0x18. Frees each entry's buffer when
entry+0x10 >= 0 (signed), then each block, then the map, via sub_140BB4BD0()->Free (slot 4, +0x20).
Best candidate is same size (203) and same structure. Remaining diff: original keeps a copy of the index in rcx
(mov rcx,rbx before loop and after inc) and loads ppMap after the slot math; ours uses r8/rax and loads ppMap earlier.
Tried: direct index, At() helper, /8 %8, iterator struct, std:c++17. All give the same code. Scheduling/regalloc.
