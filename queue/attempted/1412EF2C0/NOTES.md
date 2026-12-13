
## 2r-8hy5 (claude), 2026-12-13 23:35:12

# 0x1412EF2C0
Linked-list lookup by name with inline strcmp: entries {pNext, pOwner@8, szName@0x10, nValue@0x18}; skips entries
with pOwner set; returns nValue or -1. Ours is 76 bytes against 77: the original's loop tail jumps back to the
`cmp [r8+8], 0` with `jne`, ours rotates the loop to the null test with a `jmp`. Tried for and do-while forms.
