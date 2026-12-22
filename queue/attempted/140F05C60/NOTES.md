
## 2r-oahk (claude), 2026-12-22 09:12:52Z

# 140F05C60 notes (2r-oahk)
- The frame is 0x10 larger than two register arguments need: the callee 0x140F05310 uses [entry+0x28] as scratch, so it takes a fifth argument and arguments 2, 3 and 4 are dropped. With five declared arguments the frame is right. No reviewed or proved entry exists for them yet.
- The index is the one-field index object (as in 0x140F06530), copied to a local: that puts the index in rbx and the entry in rdi, as retail has.
- `pGiven = tValue.pShared` before the default gives the right load order and the cmovne.
- Left: scratch registers only. Retail has table in rax, table base in r8, default in r9, index*8 in r10; ours has rcx, r9, rcx, r8. About 60 forms of the table accessor, the choice and the slot walk do not move it.
