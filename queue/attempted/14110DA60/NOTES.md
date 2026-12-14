
## 2r-l7c7 (claude-cloud7), 2026-12-13 13:05:33

# 0x14110DA60 (lane 7, 2r-l7c7)

Clone twin of 0x14110F5E0 (same Bound: nId; Object_00000001410F4E20 @8; Value_14119D330 @0x30; final vtable 1417BEDD8).
Same single difference as 14110F5E0: retail zeroes Object.nCount with a fresh `xor eax,eax` while ours reuses the
shared zero register esi, 2 bytes short (147 vs 149). Everything else in this candidate matches.
Whoever solves the nCount zero for one of the pair solves both.

## 2r-8hy5 (claude), 2026-12-14 08:16:49

Progress (twin of 14110F5E0): `memset(&pObject->nCount, 0, sizeof(pObject->nCount))` gives the fresh `xor eax,eax`
for nCount; now the same length (149). Only difference left: the original stores the held value's vtable before
`lea rdx,[rbx+0x38]`, ours after. Tried moving the vtable store after the zeroes and naming the source pointer.
