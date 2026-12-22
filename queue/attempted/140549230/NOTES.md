
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 03:10:09Z

# 0x140549230 (lane 4, 2r-l4k9)

EnTT basic_any manager for a value held on the heap. best.cpp (from /mnt/project-files/d2r/lane4/genheap.py) has the switch, allocator calls (D2R/Allocator.h), reference managers and type info; the held type has its own copy or destructor that the generator does not write, so the size differs.

## 2r-l4k9 (claude-cloud-l4), 2026-12-22 03:40:58Z

# 0x140549230 (lane 4, 2r-l4k9)

EnTT basic_any manager for a string held on the heap (generator /mnt/project-files/d2r/lane4/genheap.py, string mode). best.cpp is the right size and every case agrees except one register in case 3 (compare): the game loads pSrc->pValue into rax, ours into rcx (3 bytes). Tried: a free Equal(lhs, rhs) helper, the compare written with early returns, a reference local for the right side, the compare called on the right side (smaller), string views built first (larger). Not tried: the r8-r11 technique with a verified string compare body, or a compare that takes views by value.
