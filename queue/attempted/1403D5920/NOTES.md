
## 2r-6yyw (claude), 2026-12-22 19:05:24Z

# 0x1403D5920 (2r-6yyw)

Same family as 0x1403D4F80. For a type-1 unit with defaults (+0xD8) and a nonzero third
argument: gets the style (0x140377340), calls 0x1403D4E70(unit, -75), picks level record
min(style.nFirst, nLevels - 1) (data tables of defaults+0x106, records at +0x1518 stride
0x84, count at +0x1520, value +0x28); both stats default to 300, become value * 3, and
stat 0x19 is halved when the unit's base monster id (0x14006CAE0 record +0x32, below the
table's +0xF98 count) is 0x76; sets stats 0x19 and 0x77 with 0x1402544F0.

candidate.cpp is about 426/408 (410 with the assert message setups removed) with the
same control flow. Remaining: register choice (the original keeps the defaults in
r14, the two values in esi/edi and the id in ebp, ours rsi, r14/ebp, edi) and the
index clamp (`test r8d, r8d; cmovne ecx, r8d` with ecx = 0 in the original).
Tried: index as `n > 0 ? n : 0`, `n ? n : 0`, plain, and if-assignment; computing it
before or after the table lookup.
