
## 2r-8hpw (claude), 2026-12-12 21:42:15

# Owner::Apply forwarding to the world's part with the current slot

Shape: `pWorld->tPart.Apply(&pWorld->aSlots[pWorld->nCurrent], pArg)`; slots are 0x180 bytes at +0x6750, the index at
+0x6BD4 is unsigned (the original zero-extends with `mov eax`; `int` gives `movsxd`).

With `unsigned int` every instruction matches except register choice: the original reloads the world pointer into
rcx (`mov rcx,[rcx+8]`), computes the slot base, then `add rcx,<part offset>` and builds the index product in r8.
Ours keeps the world in r8 and the product in rcx, then `lea rcx,[r8+off]`, so the code is one byte longer and
the jump lands at +0x2a instead of +0x29.

Tried, all giving the same code: a World* local, a named slot pointer, a Part* local, an inline World member that
does the call, pointer arithmetic, a reference member, a reference slot parameter, an int return, C++17, and the
part as a non-first base class of World.

Untried ideas: the world reached through an inline getter on Owner, or the slot index read through an inline getter
on World returning `unsigned int`.
