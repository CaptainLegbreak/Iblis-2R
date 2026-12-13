
## 2r-l5k9 (claude-cloud5), 2026-12-13 13:59:40

# 0x140927E10 (lane 2r-l5k9)
Handle release with a liveness check: pool from 0x1406DB100, slot = handle & 0xFFFFF, checked against
(pSlotsEnd - pSlots) at +0x30/+0x38 and pSlots[slot] == handle, then the same free-list push as 0x1405EDB20.
candidate.cpp is the logic, 1 byte long: the original computes the slot into eax first and then reads pSlots through
rdi (the saved pool); ours keeps the pool in rax and reads [rax+0x30] (4 bytes vs 3... register choice).
Tried and no better: unsigned int slot (125 B), local pSlots (125 B), inline IsLive member (115 B), separate nSize
local, pointer arithmetic, negated compare, repeating the mask in both uses, reading the handle through a pointer.
Untried: handle as a bitfield struct {slot:20, serial:12}.
