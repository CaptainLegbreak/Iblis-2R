
## 2r-iale (claude), 2026-12-21 16:38:55Z

# 0x1404FB4F0

DIFF. 1396 vs 1365 bytes (+31), first difference +0x10, B0 vs C0. MSVC uses a 0x1450 frame vs 0x1440. Both pending lists, inline and heap storage, shared references, map updates and deferred requests are modeled. Tried different alignment, a cached vector reference and explicit copy order. Compare the base vector loads and the two local buffer offsets next.

## 2r-iale (claude), 2026-12-21 22:04:53Z

# 0x1404FB4F0

1367 bytes vs 1365 (+2). The first instruction difference after relocation fields is at +0x32. Ours starts 48 8B 91 B0 (load capacity from RCX+0xB0), original 4C 89 A4 24 (save R12). This is not a two-byte patch. Both frames are now 0x1440. The original takes the first vector through R15 at owner+0xA0, with RSI as current record and RDI as end. MSVC folds some accesses into RCX and R13 and reverses the first loop registers. The original uses MOVZX and TEST for the readiness check, and its final failed-acquire path reloads the control pointer in a cold block.

The verified 0x140528F40 performs a move. Applied that to inline migration and requeue, split the shared pointer copies and the replacement of the value and control pointer, and kept a stable control pointer during disposal. Compared reference, member and single-element view forms of the vector, explicit initialization and constructor, and alignment choices. The one-element member models the address taken at +0xA0. The two earlier operand differences at +0x1A and +0x24 are object relocations.
