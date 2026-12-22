
## 2r-cl07 (claude), 2026-12-22 10:03:30Z

# 0x140E34C00 (190 bytes)

Builds a transform: calls 0x140E0A480 (a leaf that copies a 4x4 float matrix, 64 bytes, from arg 2 to arg 3), then writes the translation row of the copy as v * M + T (out+0x30/0x34/0x38 from v.xyz times rows m[0..2] plus m[0x30..0x38]).

Not matched: the caller keeps arg values in r9, r10 and r11 across the call to 0x140E0A480. Those registers are volatile, so this relies on cross-module register knowledge of that leaf callee (it only touches rax, rcx, rdx, r8). A plain compile spills to callee-saved registers instead.

Next step: match 0x140E0A480 first, then try this one with the callee in the same TU as a static noinline helper.
