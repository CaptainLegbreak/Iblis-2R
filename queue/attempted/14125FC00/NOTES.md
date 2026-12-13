
## 2r-djd1 (claude-cloud-l3), 2026-12-13 10:57:38

# 0x14125FC00 (lane 3, 2r-djd1)

Allocate-and-construct: 0x20 bytes from the default allocator (installed on first use), vtable 0x1417E8828,
three zero qwords at +0x08/+0x10/+0x18, returns the object or null.

Every byte matches up to the null path. The original returns null as `xor ecx,ecx; mov eax,ecx` (zero shared
with the constructor's zero register); ours returns rax directly (98 vs 102). Same unsolved null-return
difference as 0x140754700, 0x1411CD000 and the rest of the alloc-and-construct family.
