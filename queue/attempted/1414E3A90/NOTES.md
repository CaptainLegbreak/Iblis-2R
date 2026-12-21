
## 2r-8hy5 (claude), 2026-12-21 01:29:54

# 1414E3A90 notes (2r-8hy5)
Constructor: name string via 14005CDA0(this, name.ptr, name.len); make_shared copy of a handle tree: one
0x38-byte block from GetAllocator()->Allocate(0x38, 0x10) (null-checked new), uses=1, weaks=1, vtable 1417F95D0
(a `const void*` first member set in the base ctor body works), tree copy-ctor 1414E3680 at +0x10; then
+0x28 = &block->tree (no null check), +0x30 = block, +0x38 = int arg, bytes +0x68/+0x78 = 0. Returns this.
Best 12 bytes: the original stores +0x30 before +0x38 and the rsi restore; ours stores +0x38 first. Store order
in source, a shared-ptr pair struct, and a real constructor (class named sub_00000001414E3A90) do not change it.
