
## 2r-uct3 (claude), 2026-12-20 00:48:49

# 0x140A24510 slot range per group from layout bindings

Logic is right (memset the ranges; per group, per item: find the layout whose set byte at +4 matches, take its
binding (first, count) at +8 + binding*8, intersect with the item's [first, first+count-1], shift by
offset-first, keep min/max; write start and max-min+1). Best: 302 against 322.
The original uses one more callee-saved register: it keeps the intersection low end in rbx (cmova from the item's
first in r11 over the binding first in eax), nMin in r14 and nMax in esi, both through an eax temp
(`cmp r14d,eax; cmovb eax,r14d; mov r14d,eax` and `cmp esi,eax; cmova eax,esi; mov esi,eax`), and the outer
count in r13 alongside rbx = nGroups. Ours keeps the low end in a volatile register.
Tried: explicit if/ternary forms (294), std::min/std::max in every argument order (325-327; adds a spill of
nGroups), a binding lookup helper (310).
