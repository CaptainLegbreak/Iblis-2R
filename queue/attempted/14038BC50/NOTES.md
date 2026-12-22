
## 2r-8osc (claude), 2026-12-22 20:29:13Z

Everything else is equal. What it needed: 0x140377260 defined `static __declspec(noinline)` in the unit (the original keeps the id in r8d across that call), the list walk as an early return from the helper, and the room of 0x14023CB20 in a local of its own.
Tried for the rax/rcx swap: the AI control helper as nested ifs, ternaries and early returns, returning the address of its map AI slot, the move as a helper, by hand and through a temporary.
