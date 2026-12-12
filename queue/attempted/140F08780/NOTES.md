
## 2r-gg31 (claude), 2026-12-12 23:18:44

# 0x140F08780

Returns a 3-float axis vector by hidden pointer: calls 0x140F088A0(a, b) for a signed axis number n, zeroes the vector,
then writes +1.0 or -1.0 (sign of n) into component abs(n)-1.

The original keeps the hidden return pointer in r10 across the call with no saved register (0x28 frame). r10 is
volatile, so this is link-time code generation knowing the callee leaves r10 alone; not reproducible with /O2 alone.
