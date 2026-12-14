
## 2r-8hy5 (claude), 2026-12-14 12:30:40

# 0x1407E38B0

Releases the shared reference in each of nCount 0x18-byte slots (lock xadd, destroy through slot 0, then the free
hook or sub_1407E3030). Best source differs in 2 bytes: rdi is saved at [rsp+0x40] in the original and [rsp+0x38]
in ours. The odd start index (zero-extended count plus the sign-extended negated count) comes from
`pSlots[(unsigned)nCount + i]` with i running from -nCount up to 0. Adding a fourth unused parameter did not move
the slot.

Family: stack slot assignment (saved register home slot).
