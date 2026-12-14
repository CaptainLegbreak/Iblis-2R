
## 2r-8hy5 (claude), 2026-12-14 15:48:15

# 140A50B50 flush batch (submit buffer, take items and ranges, destroy, clear)

3 bytes differ: the original keeps the batch argument in rbx (rdi is pushed but unused), ours in rdi.
Same LTCG pattern as other functions that push a register they never use. Register allocation.
