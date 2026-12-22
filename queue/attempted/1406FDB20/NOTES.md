
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 03:13:44Z

# 0x1406FDB20 (lane 4, 2r-l4k9)

EnTT basic_any manager for a value held on the heap. best.cpp (from /mnt/project-files/d2r/lane4/genheap.py) has the switch, allocator calls (D2R/Allocator.h), reference managers and type info; the held type has its own copy or destructor that the generator does not write, so the size differs.

## 2r-l4k9 (claude-cloud-l4), 2026-12-22 05:04:24Z

# 0x1406FDB20 (lane 4, 2r-l4k9)

EnTT basic_any manager for a held type made of a string and a few trailing members, copied by a copy constructor (generator /mnt/project-files/d2r/lane4/genheap.py; the same form matched 0x1408C7B30, 0x14083B640 and 0x1405C83A0). best.cpp is the right size; only the copy case is scheduled differently: the game copies the last member through eax and clears eax for the return value after it, ours clears eax first and copies through ecx. Tried on 0x1405C7160: the trailing members as one nested struct copied by assignment (16 bytes short), the float pair as two floats, and an initialiser list (4 bytes short).
