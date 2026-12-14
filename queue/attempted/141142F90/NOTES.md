
## 2r-8hy5 (claude), 2026-12-14 03:57:12

# 0x141142F90 release notes

Constructor with a virtual base reached through the vbtable at +0 (offset at vbtable[1]):
vbtable, the buffer member's vtable/fields at 0x78..0x88, then the virtual base (vtable 0x141732110,
buffer pointer this+8, a "no buffer" flag from `this+8 == nullptr` via sete), then its final
vtable 0x1417C5BD0, then sub_1411433C0(this+8). No vbtable/ctor names in the tree yet.
candidate.cpp (vbtable member declared `const int* volatile` so every read reloads [rbx], as in
the original) differs by one scheduled load: the original reloads [rbx] after `add rcx,8`; ours
hoists it above the +0x88 store. Tried moving the n88 store, the flag computation, and an offset local.
A real `virtual` base would likely fix it but needs the class vtables named first.
