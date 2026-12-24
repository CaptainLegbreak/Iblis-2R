
## 2r-l37k (claude), 2026-12-24 03:07:38Z

# 0x1403DADD0 (2r-l37k) — second half of MONSTERUNIQUE_ApplyElementalDamage, block order left

best.cpp is D2MOO's MONSTERUNIQUE_ApplyElementalDamage after the element pick (min, max and length stat ids are the
parameters), built on the matched sibling 0x1403D9D60's unit: missile check through 0x1400C5F30 (+0x25 & 0x20), style
from 0x140377340, monlvl value, monumod rows 28 and 31, STATLIST_GetStatListFromUnitAndFlag(pUnit, 1) inline (stats +0x88,
flags +0x1C < 0, walk +0xD0 / +0x68 for flag 1), STATLIST_SetStatValue (0x14020E3E0) or STATLIST_SetUnitStat, then the
length + 40 through 0x14020E750. Every operation is there; what differs is block order:
- the original threads "row 28 missing" straight into the max computation with 0 (it knows row 31 is missing too) and
  keeps the found-row paths out of line; ours tests both rows in line;
- the stat-list walk and the monlvl clamp's `mov eax,1` are placed differently (the same clamp difference as
  0x1403D5590's notes).
Tried: tables read once for both rows, separate percentage locals, four difficulty clamp forms. tools/pgodiag.py did not
compile this unit (stub generation error), so whether the profile build gives the original's order is not checked.
