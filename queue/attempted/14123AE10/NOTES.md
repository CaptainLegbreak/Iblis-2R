
## 2r-8hy5 (claude), 2026-12-14 11:33:06

# 0x14123AE10
Protobuf mutable sub-message at +0x18 (has bit 1), template 1407136B0; the new object gets p08=0, vtable
g_1417D4E60, p10=0, b18=false. All bytes match except the schedule: the original stores [rax+8]=0 before the
`lea rcx, vtable`; ours puts the lea first. Body order, init-list and base-class splits did not move it.
Family: store scheduling.
