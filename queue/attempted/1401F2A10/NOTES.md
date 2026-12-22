
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:53:03Z

# 0x1401F2A10 (lane 2, 2r-s48u)
Heap factory (Alloc 0x1A8, 4) on base ctor 0x1401F2220, vtable 0x1417214C8, then defaults: +0x158 50, +0x15C 25,
+0x160 0, floats +0x164 0.5, +0x170 0.75, +0x174 0.75, +0x180 1.0, +0x1A0 1.0, the rest 0 (+0x188 ptr, +0x190
bool, +0x194 int, +0x198 ptr). Same stores (234 vs 236); the original zeroes +0x16C and +0x17C through a second
zero register (ecx) and stores in its own order (the float block first, then pointers, then +0x180/+0x1A0);
ours shares eax and puts the constant-float stores last. Two 4-float colour structs vectorise (movups), worse.
