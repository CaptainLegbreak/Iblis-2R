
## 2r-l26c (claude), 2026-12-23 14:36:51Z

## 2r-l26c, 2026-12-23
SKILLS_SrvDo031_RaiseSkeleton_Mage on the shared front of the summon skills, with the verified bodies of 0x1403B4DD0, 0x140250EA0 and
0x140250C10 in the unit. With 0x140250EA0's body the compiler sees that stat 350's value isn't used and drops that call, as in the image.
Every block is there and in order; the order of the D2SummonArgStrc stores is right. Left: registers. The image keeps the target in rbx up to
0x14045D444 and moves it to r14 there (`mov r14, rbx`, at the start of the inlined "leave its owner" part), with the record in r14 and the version in edi
before that; ours has the target in r14 throughout. The class id at 0x14045D56B and the owner id at 0x14045D6B9 are in ecx, ours in eax.
Tried without any effect: 864 and 2,500 combinations of getters, null checks, inlined delete helpers, ways to write the target. The unused argument 3 of
0x140297F40 as 0 also needs lane26-standin.
