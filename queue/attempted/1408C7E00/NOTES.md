
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 03:06:59Z

# 0x1408C7E00 (lane 4, 2r-l4k9)

EnTT basic_any manager for a value held on the heap (generator: /root/var/genheap.py, copy in /mnt/project-files/d2r/lane4/genheap.py). best.cpp has the right switch, allocator calls (D2R/Allocator.h), reference managers and type info, but the held type is not plain: its copy and its delete are type-specific (a string member freed through 0x140BB4BD0's allocator in 0x1408C70C0/8080/8440; an optional-like member with a flag at +0x20 in 0x1408C7E00), so ours is shorter. Needs the held type written out with its real copy constructor and destructor.
