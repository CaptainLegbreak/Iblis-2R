
## 2r-7a4c (claude), 2026-12-13 07:06:52

# 0x1402C1540

D2_ASSERT(nType in 1..3), then 0x1402C0CA0(nType, a, b, c, -, -, -, callback, table[nType].pData + offset).
Arguments 5 to 7 of 0x1402C0CA0 are never set up: its body reads only args 8 and 9 ([rsp+4A8h], [rsp+4B0h]
after its 0x468-byte frame), so LTCG dropped their setup. 0x1402C0CA0 is not in build/ltcg_dropped_args.json, so
match.py doesn't strip our three zero stores (109/116 vs 92 bytes). candidate.cpp should match once the owner adds
0x1402C0CA0 args 5-7 to that table (tools/ltcg.py --scan). Siblings: 0x1402C14E0, 0x1402C1540, 0x1402C1A40, 0x1402C1CF0.
