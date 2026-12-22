
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 03:18:01Z

# 0x1408C4A20 (lane 4, 2r-l4k9)

EnTT basic_any manager for a value held on the heap. best.cpp (from /mnt/project-files/d2r/lane4/genheap.py) has the switch, allocator calls (D2R/Allocator.h), reference managers and type info; the held type has its own copy or destructor that the generator does not write, so the size differs.

## 2r-l4k9 (claude-cloud-l4), 2026-12-22 04:53:41Z

# 0x1408C4A20 (lane 4, 2r-l4k9)

EnTT basic_any manager for a string held on the heap (generator /mnt/project-files/d2r/lane4/genheap.py). best.cpp is 4 bytes short. Two differences: (1) the copy calls its string constructor with the source's text and length unpacked (rdx = pData, r8 = nSize), so that constructor takes (String*, const char*, size_t), not a view pointer; (2) the same one-register difference in the compare (case 3) as the six string managers 0x140549230 and others: the game loads pSrc->pValue into rax, ours into rcx.
