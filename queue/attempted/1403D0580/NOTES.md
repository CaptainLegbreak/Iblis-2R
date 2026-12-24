
## 2r-l33k (claude), 2026-12-24 09:00:27Z

Seven instructions off, right size (2r-l33k, 2026-12-24). It tracks a living monster: id into the list at +0x18FE8, kind counted in the map at
+0x19008 (both undone by 0x1403D0470), and an event (type 13, that handler) in front of the unit's list at +0xE0.

Settled: `Find(pData, pData + nSize, nId) != pData + nSize` (free inline helper) gives the list's registers; a copy of the kind whose address goes to
the map and that is read back after the call keeps the kind in ebx; id stored as 0xFFFFFFFFu so it doesn't share a register with the kind's -1; the
event's eleven zero bytes as three stores; one unused trailing parameter puts the id in home slot 4 and rbp in slot 3.

Left: (1) `movsx` of the kind for the event: the original does it at the store, in eax, ours before the two calls, in ebx. Read in the same function
through `const short& index = nKind;` (event code written out, no helper) it comes late, but then rbx and rdi swap over the whole function (45 off).
(2) rbp is restored three instructions later in the original (after `sub ax, r12w`).
Tried: the helper's parameter as short, const short&, int; holders for unit and kind; lambdas; barriers; walk.py.
