
## 2r-l37k (claude), 2026-12-23 22:17:02Z

# 0x14039E390 MONSTERAI_AssignHireling (2r-l37k) — one instruction from equal

best.cpp: equiv.py finds a single difference (ours `mov ebx,[rsp+0x44]` after the 0x1402B5AA0 call, the
original `mov r9d, ebx` before it). Keys that got it here:
- helpers of the verified 0x1403C0920 (pet lookup, 0x9B packet, local noinline 0x140377260) and 0x1403B4DD0 (owner data);
- empty user constructors on D2PetInfoStrc and D2HirelingInitStrc (else /GS cookie);
- petInfo and the init call in their own `{ }` scope (shares its slot with the packet's range: frame 0x78);
- 0x14039E800 takes two arguments (as the verified 0x14039D580 declares it);
- MONSTER_SetComponent with `pUnit &&` in its test; GetUMods with an early `return nullptr`;
- the pet id read into a local before UNITS_GetRoom.

Left: the original loads nLevel once into ebx after `movzx r8d, bx` (the id, also in ebx) and passes r9d=ebx.
Declaring `const int nLevel = hirelingInit.nLevel;` before the call (any order with the id conversion, with an id
local of int/ushort/uint, an inline wrapper for 0x1402B5AA0, nLevel assigned inside the argument list) makes the
id live in rbp instead, and rbp is then saved at entry rather than inside the pet walk. Reading nLevel after the
call (best.cpp) keeps rbx/rbp right but reloads it. Smaller scheduling left when that is fixed: the 0x14023CB20
argument order and two alignment nops (pet walk, umod loop), likely from byte offsets.
