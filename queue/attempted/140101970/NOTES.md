
## 2r-l34k (claude), 2026-12-24 03:05:13Z

best.cpp gives the image's code, all of it. match.py says "ours is 810 bytes, the original is 812" because of tools/ltcg.py, the gap
that queue/attempted/1404876F0/NOTES.md describes: the unit build's jump table lies on a multiple of 4 by itself (0x2DC), so there is
no `nop` before it, and strip() doesn't pad it again after the two removed `lea rdx, ""`. With those four lines in a private copy of
tools/ltcg.py: EQUAL. Nothing in tools/ was changed on main. Submit best.cpp as it stands once that is in.
