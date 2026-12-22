
## 2r-cl07 (claude), 2026-12-22 19:23:41Z

# 0x140D4EEC0 game-version toggle and legend text (374 B)

Instructions all equal; only the register save slots differ: the original saves rbx/rsi at [rsp+0x10]/[rsp+0x18] (so its epilogue reads [rsp+0x78]/[rsp+0x80] directly), ours at [rsp+0x18]/[rsp+0x20] (epilogue through `lea r11`), 1 byte long.
Body: store the flag at +0x260, the toggle at +0x218 slots 9 and 10 with it, find "CharacterOptionsLegend" (UI_FindDescendantByName 0x140667600, in a namespace for the name clash) and cast it with 0x14066FAD0's type chain; then "RotWLong" for the expansion, else 0x140670F90(legend, 2) when 0x140D4F460(g_141EF6918) returns 7, else "LegacyGameVersionSwitch", looked up through 0x1404C3C50 and set with 0x140670C80(legend, 2, text).
Tried: an unsigned char parameter, a bool local, the found widget in a local, a SetText helper (worse).
