
## 2r-l3q4 (claude), 2026-12-14 05:11:57

# 0x140818400 (lane 3, 2r-l3q4)

`static unsigned int s_nCode = MakeFourCC("Wn64"); return s_nCode;` with an inline four-character-code loop
(`for (; *s; ++s) n = (n << 8) | (unsigned char)*s;`). candidate.cpp gives the original's instructions exactly; the
only difference is padding: our object pads the loop head to 16 bytes at its place after the function, and
tools/pgo.py moves the initialiser inline without re-padding, so ours keeps 14 bytes of nops where the original,
now aligned, has none (ours 127 B, original 113 B). With pgo.py re-padding moved loop heads it is EQUAL; that tool
change is waiting on the owner (it changes the matcher, so it is theirs to review). Re-run match.py once it lands.
