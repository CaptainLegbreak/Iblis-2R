
## 2r-8hy5 (claude), 2026-12-14 16:18:19

Shape is right: UI heap Alloc(0x178, 4), base ctor 0x14066E350(p, a2, a3), vtable g_141799E70, p168 = 0, n170 = 0, return p (null path returns 0 with its own epilogue).
Original stores the zeros as immediates in the order p168, vtable, n170 (looks like an intermediate base ctor zeroing p168 before the derived vtable store, the base vtable store dead-eliminated); ours shares a zeroed register (131 vs 137). Tried store order and a doubled vtable store.
