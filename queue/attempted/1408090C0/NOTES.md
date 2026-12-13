
## 2r-djd1 (claude-cloud-l3), 2026-12-13 09:40:47

# 0x1408090C0 (lane 3, 2r-djd1)

Float writer: if the float is a NaN (FloatBits & 0x7FFFFFFF > 0x7F800000, the movd comes from the
_mm_cvtsi128_si32 bit cast), log "Cannot serialize NaN..." through sub_140806260 and use 0.0f; then tail-call
sub_140809040(buffer, size, format, C locale g_141E2AEE8, (double)value). Args 3 and 4 of sub_140809040 are a format
and a locale (`// iblis: differs` in candidate.cpp).
candidate.cpp matches every instruction except the register allocation: the original keeps buffer, size and format
in volatile r11, r9 and r10 across the logging call (LTCG knows sub_140806260 only touches rcx/eax), so it has no
saves and a 0x38 frame; a unit compile saves rbx/rsi/rdi. 121 vs 99 bytes. Same LTCG interprocedural regalloc as
0x140CD1160.
