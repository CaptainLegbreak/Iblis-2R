
## 2r-l38k (claude), 2026-12-23 22:59:43Z

# 0x140300880 unit condition test (nine kinds), 772 B, D2R only

Called from 0x1402C12C0 (verified, which types every argument void*). The body reads them as
(data version byte, kind 0..8, unit, owner unit, value), so candidate.cpp declares it that way with a differs line.
Kinds: 0 unit type == value (value 0..5); 1 class id == value; 2 tail call 0x140300510(version, unit, owner);
3 monster (missile or item swaps to the owner) whose monster data word at +0x1A has a bit of value;
4 item whose ItemsTxt record (0x14025BCE0(unit byte +0x1BD, class id)) has short +0x12E == value, -1 if no record;
5 item whose item data quality (+0) == value, 2 if no item data; 6 tail call 0x140300760(unit, owner, value);
7 game-state object test: picks 0x141E15428/30 when unit flags +0x128 has 0x4000000, else 0x141E15418/20,
  takes a counted hold on it (same hold model as 0x140300760's NOTES) and calls its vtable slot 3 with the unit;
8 monster (same owner swap) whose 9 mod bytes at monster data +0x20 include (byte)value.

candidate.cpp (variant x): kinds 0, 1, 2, 4, 6 and 7 compare equal block by block. Left:
- kinds 3 and 8: the image writes the swap as `add eax,-3; cmp eax,1; ja; mov r10,r9; test r9; je`. `type == 3 || type == 4`
  gives the branch but `sub eax,3`; `(unsigned)(type - 3) <= 1` gives the `add` but MSVC turns the swap into cmova.
- kind 5: the image keeps "2 if no item data" in a register and duplicates the return (`mov ecx,2; cmp ecx,eax` and
  `mov ecx,[rcx]; cmp ecx,eax`); our forms either merge the two or compare with an immediate.
- the hold's release uses eax/edx where ours uses ecx/eax.
climb.py can't follow the jump table here (score stays flat), so this needs hand work per case.
