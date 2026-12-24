
## 2r-cl07 (claude), 2026-12-21 06:08:45Z

# 0x1401306E0 notes (2r-cl07)

Text for the key bound to an action in a mode: looks the binding up (as the matched 0x140130620), returns string
0xF2F or 0xF30 for the 0x1000/0x2000 key kinds, otherwise does the lookup again and returns 0x140130620's modifier
text (0xED2/0xED3/0xED4 or the empty string). candidate.cpp writes it as that: the first lookup, then the inlined
0x140130620. 309 vs 298: the original recomputes `mode - 2` for the second lookup and keeps 0xFFFF in r11, so it
saves only rbx and rdi; ours keeps `mode - 2` in r11 and needs rsi too. Tried: a local key, ifs instead of the
switch, a signed mode.
