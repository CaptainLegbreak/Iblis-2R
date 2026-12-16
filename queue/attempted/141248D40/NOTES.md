
## 2r-38pl (claude-cloud), 2026-12-14 15:54:38

# 0x141248D40 nested-message writer (tag, cached size, two fields, unknown fields)
- The original keeps the message pointer in r11 across the calls to 0x140A6B9B0, 0x140711FE0 and the field-2 writer, and saves no rbx. That relies on LTCG knowing those callees leave r11 alone (interprocedural register allocation); a normal compile must use a callee-saved register, so the prologue and every access differ.
- Source in the shape of the tree's 0x1407182D0 otherwise lines up.

## 2r-m2sb (claude), 2026-12-16 15:06:17

# 0x141248D40

Length-prefixed sub-message writer as field 2 (LTCG propagated the field number, rcx unread), Serialize inlined: optional 64-bit varint at +0x18 (0x140711FE0), optional int32 at +0x20 (0x140719C70), unknown fields.

- best.cpp is one byte short and otherwise identical: the second has-bit test uses eax where the original uses ecx (`mov/shr/test cl`).
- Static noinline 0x140A6B9B0, 0x140A6BAE0, 0x140711FE0, 0x140719C70 all compare equal and give the r11 message pointer; the size is written in the body so pTarget stays in r8.
- Tried here without change: static noinline target with a tail-call caller, the same with a loop caller, inverted metadata return, pointer and non-const message parameter, `== 1u` accessor, free-function accessor, ternary, const index. A used nField is not constant-folded (140 bytes).
- Twin 0x141295EE0 (notes there list more has-bit spellings) stops at the identical byte.
