
## 2r-8hpw (claude), 2026-12-12 21:36:34

Same shape as 0x1400876C0 (released with notes): the original spills rcx to its home at entry and builds the moved handle in
that slot; ours uses rdx's home (42 vs 46 bytes). The verified twins 0x14006C9F0/0x14006CA40 (member at +8) are the template.
Tried here the twin's best source only; see 0x1400876C0's notes for the eleven shapes already ruled out.
