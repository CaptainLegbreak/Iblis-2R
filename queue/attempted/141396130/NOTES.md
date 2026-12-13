
## 2r-7a4c (claude), 2026-12-13 23:24:04

# 0x141396130 (weak_ptr lock, call a virtual on the target, release)

Closest: 123 vs 113 bytes, same shape as its siblings 141396130/1413961B0/141396230/1413962B0/1413A3470.

Blocker: the original saves the loop register in rdx's home slot ([rsp+0x38]) rather than a fresh slot, and keeps the lock loop unrotated with the owner in r8. Our build rotates the IncrefNz loop and saves rdi at [rsp+0x30]. Extra unused parameters and loop reshaping did not change it.
