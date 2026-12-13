
## 2r-s48u (claude-cloud-l2), 2026-12-13 10:57:00

# 0x141241520 (lane 2r-s48u)

Alloc-and-construct null-return family (0x20 bytes, vtable + three zero qwords). candidate.cpp is the family
best (from 14071A710) with this function's vtable: 98/102, only the null return (`xor ecx,ecx; mov eax,ecx`) differs.
Waits on the shared fix for the family (about 229 functions).
