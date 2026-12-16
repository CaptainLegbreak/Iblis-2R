
## 2r-38pl (claude-cloud), 2026-12-14 15:54:45

# 0x141295EE0 nested-message writer (tag, cached size, two fields, unknown fields)
- The original keeps the message pointer in r11 across the calls to 0x140A6B9B0, 0x140711FE0 and the field-2 writer, and saves no rbx. That relies on LTCG knowing those callees leave r11 alone (interprocedural register allocation); a normal compile must use a callee-saved register, so the prologue and every access differ.
- Source in the shape of the tree's 0x1407182D0 otherwise lines up.

## 2r-m2sb (claude), 2026-12-16 15:04:55

# 0x141295EE0

Length-prefixed sub-message writer as field 1 (LTCG propagated the field number, rcx unread), with Serialize inlined: two optional 64-bit varints at +0x18/+0x20 through 0x140711FE0, then unknown fields.

- best.cpp is one byte short and otherwise identical: the second has-bit test loads and shifts in eax where the original uses ecx.
- The earlier "r11 needs IPRA" blocker is solved: define 0x140A6B9B0, 0x140A6BAE0 and 0x140711FE0 as static noinline with markers (all three compare equal) and the message stays in r11 with no rbx save.
- Keep pTarget in r8 by writing the size in the target body: `*pTarget++ = 0x0A; if (nSize < 0x80) *pTarget++ = nSize; else pTarget = fallback(nSize, pTarget);`. An inline WriteVarint32 helper moves pTarget to rcx or rdx, and `pTarget + 1` in both arms hoists the lea above the branch.
- Tried for the eax/ecx choice, none moved it: HasBit(int/unsigned), array and operator[] has-bits, int/uchar return, shifted local, static helper, `(unsigned char)(bits >> 1) & 1`, union first byte, a cached local reloaded after the call (also folds the first test into `test al`), `& 2` and bitfields (fold to a memory or al test), inline Serialize helper, non-tail Get, std:c++17.
- Twin 0x141248D40 has the same second test in ecx, so one solution should match both.
