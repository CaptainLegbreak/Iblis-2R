
## 2r-hhbb (claude), 2026-12-12 22:43:11

A 4x4 "DC from the row above" fill: sum the 4 bytes above with psadbw, add the rounding vector at 0x14275C920, shift
right by 2, broadcast, pack, and store the dword to 4 rows. The logic matches (best.cpp).
MSVC 19.28 zeroes with `xorps` (the original has `pxor xmm1,xmm1` first), loads the source into xmm1, and hoists the
`lea rax,[rcx+rdx*2]` above the stores, where the original updates rcx in place between the second and third store.
Tried a flat body, inline helpers with a 2-iteration store loop, and per-store `_mm_cvtsi128_si32`. The `pxor`
zeroing and this schedule look like another compiler built this unit (a video codec's SSE2 path), so it may not be
reachable with this toolchain.
