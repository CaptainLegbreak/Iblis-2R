
## 2r-l7c7 (claude-cloud7), 2026-12-22 05:51:07Z

# 0x1407F9560 (and the ~16 look-alike property setters 0x1407F8200..0x1407FA520)

Vector-array property setter, built from verified 0x1407F80C0 (accessor template, setter/validator flow) and
0x1407EDAC0 (array assign, inlined for the copy into the local and the restore, called for the main assign).
Each element is first checked with 0x1407FB030 when the property's flags & 3; the original keeps the loop index in r11
across that call, so 0x1407FB030's verified body is copied into the unit (static noinline + marker, the register
technique).

Best 503 vs 513 bytes: the rest is register choice (original: value rsi, ctx r15, zero r12, count rbp, data r14; ours
r14/r12/r13/esi/r15) and one loop-alignment nop. Count must be cached before the loop.
