
## 2r-8hy5 (claude), 2026-12-14 17:17:37

# 0x140CF2AB0
Scalar deleting destructor: free the name string (cap at +0x30) via IAllocator_415AEB00, call sub_140CF2B40 on the child at +0x10, free self via GetAllocator when flag 1. Matches except the original calls sub_140CF2B40 without setting rcx (LTCG dropped the unused first argument), so ours is 3 bytes longer (mov rcx, rdi). ltcg_dropped_args family.
