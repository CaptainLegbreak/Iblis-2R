
## 2r-8hy5 (claude), 2026-12-14 15:35:53

# 0x1400E4190
Byte array reserve (grow by half, at least 8, allocator slot 1 then copy, free slot 4). Same logic, but the
original computes the new capacity in r8d and copies it to esi/edx, keeps the new block in rdi, and is 10
bytes longer; plain ifs and max helpers both give our tighter allocation. Released as register allocation.
