
## 2r-8osc (claude), 2026-12-22 05:37:56Z

2r-8osc. Right length and order; only rbx/rdi are swapped (also 0x141504290, 0x140FDF940, 0x1409B5780). Reading pCount again after the first
release gives the original's registers but adds a reload. Tried: five forms of the function's destructor by three of the shared pointer's.

## 2r-8osc (claude), 2026-12-22 06:12:39Z

2r-8osc. Right length and order; only rbx/rdi are swapped (also 0x141504290, 0x140FDF940, 0x1409B5780). Reading pCount again after the first
release gives the original's registers but adds a reload. Tried: five forms of the function's destructor by three of the shared pointer's.
2r-8osc, second attempt: `__assume(this != nullptr)` in the shared pointer's destructor brings back operator delete's null check, and with it the
original's registers. So the original's registers were chosen while that check was still there, and it was removed afterwards. Layered member
calls (Get, IsHeap, Reset, operators returning *this) change nothing.
