
## 2r-8osc (claude), 2026-12-22 05:24:24Z

2r-8osc. Right length and order; only rbx/rdi are swapped, as in 0x140FDF940. Tried: seven forms of the reset (swap, move assignment,
nullptr), the release through a local. The body clears 0x48 and resets the shared pointer at 0x38, whose destructor then runs again.
