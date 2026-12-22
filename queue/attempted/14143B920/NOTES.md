
## 2r-8hy5 (claude), 2026-12-22 11:03:40Z

# 14143B920 (2r-8hy5)
Move ctor of an array of 0xC8-byte elements (element move ctor sub_141439980 out of line); same shape as 140094F70 (see its notes):
capacity top bit = not owned; owned: steal and clear the source; not owned: n = (src + size) - src (the 0xA3D70A3D70A3D70B divide),
D2R/Allocator.h D2_GetAllocator()->Allocate(n * 0xC8, 16) (gives `call [r9+8]` here), move-construct each, size = n last.
Best 281 vs 288. Left: our compile hoists the `o.pData` load above the capacity test (shared by both paths), which costs the
original's register set (this r14, zero r8, no rbx save in the fast path). The original reads it separately in each path
(fast path `mov rax,[rdx]` after the test, slow path after `imul rcx,[rdx+8],0xC8`). A 16-byte span member copy stops the hoist
but gives movups; reading through another union member or a ConstructRange helper does not stop it.
