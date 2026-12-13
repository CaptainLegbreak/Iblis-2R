
## 2r-7a4c (claude), 2026-12-13 07:08:21

# 0x1401DCA60

After the call to 0x14021BED0 the original still uses r8 (the out pointer) and r9 (count at +0x6A4): volatile registers kept live across a call, so LTCG register knowledge. Computes {max((n+3)/4,1)*4, 1} or {4, 1}.
