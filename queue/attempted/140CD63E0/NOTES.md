
## 2r-cl07 (claude), 2026-12-22 11:45:00Z

# 0x140CD63E0

For "LeftSkillStats" and "RightSkillStats" (found with 0x140667550) takes the "Tooltip" child (0x140667600), keeps it only when its class derives from the text widget class (0x140672D80), and assigns its text (+0x88/+0x90) to the panel strings at +0x1E8 and +0x210 (0x140069E00).

Bytes are EQUAL. Blocked only by the tree name clash (docs/CONSISTENCY.md, Name clashes): 0x140667550 and 0x140667600 are both UI_FindDescendantByName in the tree and this function calls both, as does 0x140D099C0. This source declares 0x140667600 as sub_0000000140667600 with an iblis: differs line and can be submitted once one of the two is renamed in the tree.
