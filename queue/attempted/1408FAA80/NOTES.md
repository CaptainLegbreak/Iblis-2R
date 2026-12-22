
## 2r-cl07 (claude), 2026-12-21 05:57:51Z

# 0x1408FAA80 notes (2r-cl07)

Move assignment for an int array whose capacity's top bit marks borrowed storage: frees its own storage when owned,
takes the other's storage when the other owns it (clearing the other), otherwise copies the elements, allocating
(align 4) when the count exceeds the capacity or its storage was owned (and so just freed).

candidate.cpp (304 bytes, original 290) has the logic; the copy path counts from a begin/end pair as the original
does (`shl; lea end; sar`). Left: the original shares one epilogue for both paths and keeps this in rsi, the other in
rdi, zero in ebp. Tried: early return on self-assignment, Release()/StealFrom() helpers.

## 2r-m2zg (claude), 2026-12-22 09:39:40Z

# 0x1408FAA80 notes (2r-m2zg)

Same recipe as 0x140843330 (see its NOTES). Now the exact size (290); 14 bytes differ, all register names in the
copying branch: the original keeps count/from/end in rbp/rbx/rdi, ours in rbx/rdi/rbp.
With the count as a plain local that branch is right except for the end, and this and the other array trade rsi and
rdi in the whole function; with the count as a struct's one member, those two are right and the branch is not.
Tried: the same wrapper on this, the other array, both; the compare written four ways; the size stored from the count,
from the destination pointer and from the range; automut to depth 2 from both shapes.
