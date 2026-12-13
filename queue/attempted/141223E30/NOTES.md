
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 11:26:48

# 0x141223E30 (lane 4)

Allocates a 0x28-byte object through the default allocator, sets its vtable (g_1417E0FB0), stores the tag
0x656E5553 at +0x20 and zeroes the rest. Its null path is `xor ecx,ecx; mov eax,ecx`: the alloc-and-construct
null-return family (see 0x140D6D9B0 and 0x141177DB0, about 229 functions). Set aside, untried, until the
matcher-side answer on that family. Placement new with a ternary (as in 0x1411B3130) gives the other null
path shape (`mov rcx,rax` and a separate `add rsp; ret`), not this one.
