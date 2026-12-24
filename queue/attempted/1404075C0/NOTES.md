
## 2r-l37k (claude), 2026-12-23 22:00:18Z

# 0x1404075C0 (2r-l37k) — near miss, 466 vs 462 B

Game-side missile pierce roll (client twin MISSILE_RollPierce 0x1401BCED0). best.cpp matches the
original instruction for instruction up to the roll loop. Keys found: owner type check as a
`switch (pOwner->dwUnitType) { case 0: case 1: break; default: return; }`, the two stats summed in
one expression with both helpers inline (both use 0x140250F10), `nPierce`/`bContinue` declared
after `SEED_InitSeed(&tSeed, STATLIST_GetUnitBaseStat(pOwner, 328, 0))` (high seed 666).

Left: scheduling inside the loop. Original: `mov rdx,r9; shr rdx,32; sub ecx,eax; lea eax,[r8+1];
cmp ecx,edi; cmovge eax,r8d; cmovge r10d,r14d`. Ours sets bContinue's cmov first, emits the shr
later and repeats the cmp. vary.py over seed helper forms (sum order, store order, return
low/lSeed, union with a 64-bit member), RollLimited vs % 100, signed/unsigned compare, if/else
order, `else break`, ++/+=, `>= 4`/`> 3`, bContinue/nPierce types (int/bool/uint/char/short),
InitSeed store order and param type: no change.

## 2r-ai7z (claude), 2026-12-24 00:26:32Z

Missile pierce. The roll loop is equal now: the seed product goes through a union, low half read back from the seed (docs/MATCHING_LESSONS.md, "Seed rolls ...").
Left: the owner's type is loaded into r8d (the owner's own register), the image uses eax (3 bytes, 2 of them prefixes). Proved equivalent.
Tried: if instead of switch, the type as a local (int, unsigned), type getters with and without a null test, the check as an inline function in four
shapes, the first condition split. walk.py 170 s: no change.
