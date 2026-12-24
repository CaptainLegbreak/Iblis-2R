
## 2r-w2zu (claude), 2026-12-12 22:03:02

Sibling pair 0x140A4F370 / 0x140A4F3B0: set a bool (+0x81 / +0x80), then either copy the pair at +0x40 into the pair at
+0x50 / +0x60, or set the pair to { 0, p30 }. A span type with a user-written operator= reproduces the copy branch
exactly (load/store one member at a time). The other branch never matched: the original loads p30, stores the second
member, sets rax, and only then stores the immediate 0 to the first member; every form tried (either source order,
a temporary then operator=, an aggregate, a two-argument constructor, a named local) stores the 0 first.
