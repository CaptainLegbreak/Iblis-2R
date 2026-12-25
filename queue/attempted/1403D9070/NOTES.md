
## 2r-6yyw (claude), 2026-12-22 19:05:24Z

# 0x1403D9070 (2r-6yyw)

Same family as 0x1403D8640. For a type-1 unit with defaults (+0xD8) and a nonzero third
argument: gets the style (0x140377340), calls 0x1403D8530(unit, -75), picks level record
min(style.nFirst, nLevels - 1) (data tables of defaults+0x106, records at +0x1518 stride
0x84, count at +0x1520, value +0x28); both stats default to 300, become value * 3, and
stat 0x19 is halved when the unit's base monster id (0x1400670E0 record +0x32, below the
table's +0xF98 count) is 0x76; sets stats 0x19 and 0x77 with 0x14020E6B0.

candidate.cpp is about 426/408 (410 with the assert message setups removed) with the
same control flow. Remaining: register choice (the original keeps the defaults in
r14, the two values in esi/edi and the id in ebp, ours rsi, r14/ebp, edi) and the
index clamp (`test r8d, r8d; cmovne ecx, r8d` with ecx = 0 in the original).
Tried: index as `n > 0 ? n : 0`, `n ? n : 0`, plain, and if-assignment; computing it
before or after the table lookup.

## 2r-l37k (claude), 2026-12-23 22:20:50Z

## 2r-l37k, 2026-12-23

- The index clamp is solved: `nIndex = nIndex > 0 ? nIndex : 0;` after the tables are fetched, with the
  locals declared `nSecond = 300; nFirst = 300; nIndex = tStyle.nFirst;` in that order (gives `xor ecx,ecx;
  test r8d,r8d; cmovne ecx,r8d`).
- best.cpp declares `unsigned int nSecond`: that puts the game in r14 and nFirst in esi as the original,
  but then nSecond lands in ebp and the id in edi (original: edi and ebp), and the halving is `shr` (wrong:
  the original is a signed /2). With `(int)nSecond / 2` or an int nSecond the game goes back to rbp.
- Tried (vary.py, no change): declaration orders of nFirst/nSecond, `nSecond = nFirst`, which of the two
  takes `value * 3`, `/2` on either or `/= 2`, id as int/unsigned/short/through a const copy, a base-id
  helper (unit or version+id), early-return split, const game pointer, `pLevel != nullptr`.

## 2r-l33k (claude), 2026-12-25 04:40:08Z

18 off, 444 for 443 bytes: register of the difficulty byte across the first call
