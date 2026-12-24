
## 2r-gg31 (claude), 2026-12-13 00:01:06

Mode check: false unless the ready flag (+0xAD7) is set and the mode (+0x160) is at least 0x190;
for mode 0x191 / 0x197 a settings flag (+0x3AF / +0x3A6 of the object at +0x18) makes it return
the allowed flag (+0x1275); otherwise true. Logic in candidate.cpp is right and the size is the
same. Two layout differences remain: the original loads the mode before testing the ready flag,
and it lays out the 0x197 block before the 0x191 block. if/else chain, switch, ternary chain and
a bool-temporary form all keep the load after the branch.
