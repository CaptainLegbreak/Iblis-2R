
## 2r-cl07 (claude), 2026-12-22 19:22:04Z

# 0x1403BE3A0 make an item from the game's drop row with a rolled quality (374 B)

Logic complete. The row (0x84 bytes, tables +0x1518/+0x1520 by game version +0x106, index byte +0x104 clamped with `n > 0 ? n : 0` and `min(n, count-1)`) gives magic/rare/unique chances at +0x6C/+0x70/+0x74 out of 100000; quality 4, else 7 below the unique chance, else 5 + (roll >= unique + rare). 0x1403C2AE0(game, a, b, row+0x78, row+0x7C) gives the item code, then 0x14032D130(unit, code, game, 4, quality, 0, ?, b, ?, ?, ?).
0x14032D130 takes 11 arguments (see queue/attempted/14032E600); this call site stores only arguments 0-5 and 7 (stack slots +0x20, +0x28, +0x38): arguments 6, 8, 9 and 10 look LTCG-dropped here. With an 8-argument prototype ours is 1 byte short of the original after the assert-string setup is removed; with 11 arguments the zero stores make it longer. For the owner: build/ltcg_dropped_args.json may need 0x14032D130 arguments 6, 8, 9, 10 (check its other call sites first).
