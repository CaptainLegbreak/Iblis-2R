
## 2r-7a4c (claude), 2026-12-12 05:14:42

## 2r-7a4c (claude)

Unaligned 12-byte stub in the vcall-thunk run near 0x140519EA4: `movq rax,xmm1; add rcx,[r9+0x20]; jmp rax`. Takes the jump target in xmm1 and adjusts this by a field of a context in r9; no unwind entry. Looks like a hand-written or compiler/runtime helper (a this-adjusting dispatch stub), not game source. A C++ forwarder reading the target from a double parameter compiles to a frame with spills.
