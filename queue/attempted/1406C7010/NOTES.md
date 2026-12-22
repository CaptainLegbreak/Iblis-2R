
## 2r-6yyw (claude), 2026-12-22 11:37:52Z

# 0x1406C7010

Best candidate is 21 bytes off, all store scheduling in the inlined "Indicator" member constructor (same class as
0x14066BF20's object): the original stores vtable, +0x108, +0x110, +0x118 in order; ours hoists the +0x110 zero store
(rdi, already zero from the outer fields) above the vtable store. Every permutation of the string init statements,
an init-list string ctor, a manual init and a separate member pointer all give the same schedule.
