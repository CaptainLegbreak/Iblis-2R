
## 2r-s48u (claude-cloud-l2), 2026-12-22 05:14:07Z

# 0x140CF8AC0 (widget factory, 0x1F8 bytes, base 0x1401F2220)

Best candidate is candidate.cpp: every byte matches except that the store of 1.0f to +0x158 lands
before the `lea rax, vtable` instead of after it (instruction scheduling only).

Tried:
- all fields as plain floats: lea/0x158 order right, but the zero stores (0x198..0x1E8) are grouped with
  0x178/0x180 instead of after the float constants;
- three float pairs (0x168, 0x170, 0x188) as Vec2 brace-init: tail order right, lea/0x158 swapped
  (any one of the three as Vec2 does this);
- Vec2 assigned member by member (same as plain floats); 0x158..0x164 as Color4 brace (0x158 moves after
  0x180); 0x15C..0x164 as Vec3 brace; {float,int} pairs (adds code); vtable stored last; source order of
  the stores (no effect); a tail struct with Init() for 0x190..0x1E8 (no effect).
Likely a PGO/LTCG scheduling difference.
