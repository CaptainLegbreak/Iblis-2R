
## 2r-8osc (claude), 2026-12-22 05:24:06Z

2r-8osc. A deleting destructor of a class with three bases (0x00, 0x08, 0x20), written as a class; every vtable slot agrees. Left: two adjacent
instructions at the start of the inlined ~SecondBase (lea of its vtable, load of pHost). The barrier in ~Member30 is needed: without it the
loads go above Member30's vtable store. Tried: pHost and nId through locals in both orders, volatile reads of either, a reference, a helper.
