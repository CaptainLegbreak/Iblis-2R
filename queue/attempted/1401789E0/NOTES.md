
## 2r-uct3 (claude), 2026-12-12 23:52:21

Shape: class id = unit ? unit->nClassId(+4) : -1; type = unit ? unit->nType(+0x1BD) : 0; record = sub_000000014006CAE0(type, id); if (record && record->bit0 at +0x3D) tail-call sub_00000001400E28D0(unit, <unused>, 0x48).
The second argument of sub_00000001400E28D0 is never set (dropped by whole-program optimization). In the null branch the original reuses rcx==0 as the type and puts the null branch first (jne); every form tried here emits `xor cl, cl` and a je layout (70-74 vs 75 bytes).
