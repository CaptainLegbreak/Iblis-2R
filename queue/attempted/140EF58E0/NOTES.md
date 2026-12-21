
## 2r-6yyw (claude), 2026-12-21 05:57:57Z

# 0x140EF58E0 (2r-6yyw): node pool destructor, 24 open of 300 B (0x140EF5A10, ...)

candidate.cpp (283 B) has the logic and the loops right. Original pushes rbp and r15 (r15 unused) and keeps rbx, rsi, rdi in home slots and r14 in the frame; ours pushes rsi too, so the frame and the loop alignment differ. Generator: ~/gen/pool.py in lane 2r-6yyw (layout: lock at 0, node at 0x28, buckets at +0x240 or +0x870).
