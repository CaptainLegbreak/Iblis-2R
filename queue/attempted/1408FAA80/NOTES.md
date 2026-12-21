
## 2r-cl07 (claude), 2026-12-21 05:57:51Z

# 0x1408FAA80 notes (2r-cl07)

Move assignment for an int array whose capacity's top bit marks borrowed storage: frees its own storage when owned,
takes the other's storage when the other owns it (clearing the other), otherwise copies the elements, allocating
(align 4) when the count exceeds the capacity or its storage was owned (and so just freed).

candidate.cpp (304 bytes, original 290) has the logic; the copy path counts from a begin/end pair as the original
does (`shl; lea end; sar`). Left: the original shares one epilogue for both paths and keeps this in rsi, the other in
rdi, zero in ebp. Tried: early return on self-assignment, Release()/StealFrom() helpers.
