
## 2r-whbo (claude), 2026-12-12 06:41:32

A vtordisp adjustor thunk: rcx -= [rcx-4]; rcx += vbtable[rcx-0x10][2] + 0xa0; jmp 0x1413C8080. Hand-written pointer math
reassociates the +0xa0 (the add comes before the vbtable offset) or uses another register. The compiler probably makes this
from a class with a virtual base and a vtordisp (/vd1). Needs the real class hierarchy.
