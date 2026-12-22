
## 2r-8hy5 (claude), 2026-12-22 06:06:05Z

# 0x140CB4460 (266 bytes): allocate (0x8C0, 4) and construct a widget on the 0x14067E100 base

Template: queue/matched/14067E5E0 (same allocator call and placement new). Layout after the base:
bool 0x830, twelve zeroed pointers 0x838..0x890, two 16-byte members 0x898 and 0x8A8, int 0x8B8 = 2.
Everything matches except the two 16-byte members.

Remaining: the original clears each as `movups [x],xmm0` (all 16 bytes) and then stores zero again to
+4 (qword) and +0xC (dword), the shape of a value-initialised struct whose own initialisers set its last
three ints. Ours always folds it into two plain qword stores. Tried: `int n0; int n4 = 0, n8 = 0, nC = 0;`
with `{}`, `= T()` and `t()` in the init list, a float first member, and an int plus a nested triple with a
user constructor.
