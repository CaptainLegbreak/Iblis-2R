
## 2r-l22d (claude), 2026-12-23 15:02:34Z

Best source: b0.cpp (score 3.25 with this chat's scorer; one byte short). Only the seed roll of the one-in-five freeze differs, at +0x1EE:
the image keeps lSeed in r8 and copies `mov ecx, r8d` before the high half is stored, then takes roll % 100 with `mul r8d` and `sub ecx`;
ours keeps one register (rcx) for both. Tried: every order of the two seed stores, a union store, a local seed copied back, a forced or plain
inline roll, 64-bit return, the percentage helper with int and unsigned results, and 2,400 permuter edits.
Solved on the way: the difficulty from 0x140377340 is read through a two-member struct returned by an inline helper.
