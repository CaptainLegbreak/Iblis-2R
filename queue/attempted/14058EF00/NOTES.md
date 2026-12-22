
## 2r-9zy1 (claude), 2026-12-22 00:24:41Z

# 0x14058EF00

Draft from tools/family.py; what each gave:
- family of 1401B1320: INCONSISTENT the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md): candidate.cpp:148: function sub_00000001401B27F0 is declared void(PoolVector_14058EF00*,unsigned long long) here but void(PoolVector_1401B15C0*,unsigned long long) by its declarations in 28 unit(s); use that

## 2r-l7c7 (claude-cloud7), 2026-12-22 01:29:21Z

# 0x14058EF00: EnTT registry assure (twin of a verified function), EQUAL only with tlssched
Ported from its verified twin with clone_port.py, then fixed: the pool vtable slot markers (read from the image's vtable), the callable helper 0x1401AE050, the two storage-vtable functions, and the verified prototypes. It is EQUAL, but only with the matcher's reordering of the instructions around the thread-local read (tools/tlssched.py), which the owner has not answered on yet. Source saved at /mnt/project-files/d2r/lane7/ready/needs-tlssched/14058EF00.cpp; submit it as is once tlssched is approved.
