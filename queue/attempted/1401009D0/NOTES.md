
## 2r-8hy5 (claude), 2026-12-22 06:02:46Z

# 0x1401009D0 (266 bytes): store a skill-slot packet into g_141E12330

Candidate is 3 bytes short of the original; everything else lines up instruction for instruction.
- Player version: `if (GetUnit(g_PlayerIndex)) { p = GetUnit(...); return p ? p->tableIndex : 0; } return g_141D67CD0;`
  then `D2_ASSERT(v >= 1 && v <= 3)`: the null unit falls into the range assert, so the two share one halt block.
- bLeft (w & 0x8000) declared before the id (w & 0xFFF) gives edi/ebx as in the original.
- Slot type under `#pragma pack(4)` with a `long long` at 0x10 (0xFF) gives the movsd copy; size 0x1C.

Remaining: the original writes the bool as `setne al; mov [rsp+0x28],al` and the last int as
`xor edx,edx ... mov [rcx+r8+0x1e12348],edx`; ours uses `setne [rsp+0x28]` and an immediate 0 store.
Tried: field-by-field fill, a constructor with/without a defaulted last argument, temp then pointer copy.
