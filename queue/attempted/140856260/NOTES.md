
## 2r-cx7a (claude), 2026-12-20 01:37:12

# 0x140856260 (chat 2r-cx7a)

Destructor body: stores vtable 0x1417598A0, then 0x140855A40(this+0x418), 0x14098C480(this->+0x3D0) when set,
0x1408563B0(this+0x38), then releases three shared references (value, control block) at +0x28/+0x18/+0x08, control
block as RefCount_000000014006BF60 (Destroy slot 2, DeleteThis slot 3, uses +8, weaks +0xC).

Best (240 bytes, 20 off): an explicit function with a volatile vptr store and a `__forceinline` release helper that
copies the control-block pointer into a local first and tests the weak count as `nWeaks - 1 == 0` (both needed for
size and instruction selection). Only difference: the original keeps `this` in rbx and the control block in rdi;
ours has them the other way round.

Same result (20 off) with a real destructor plus `__forceinline` member destructors, a non-volatile vptr store,
grouping the three refs in a sub-object, and C++17. Plain `inline` helpers are not inlined in one unit (89 bytes).
Next idea: write the class with its real vtable (protobuf-style message, many slots at 0x1417598A0) so the vptr
store is compiler-made.
