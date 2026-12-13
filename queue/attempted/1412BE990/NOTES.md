
## 2r-djd1 (claude-cloud-l3), 2026-12-13 16:25:21

# 0x1412BE990 (lane 2r-djd1)
Alloc-and-construct on the default allocator, size 0x20 align 0x10, vtable 0x1417F5598, zeroes qwords 8 and 0x10,
word 0x18, byte 0x1A. NOT the null-return family: the original stores immediates (mov qword [rax+8],0 before the
vptr store) and returns rax on the null path. Placement-new forms give the shared-zero register form (105) or 96 bytes.
