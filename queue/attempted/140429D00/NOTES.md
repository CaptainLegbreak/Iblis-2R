
## 2r-l7c7 (claude-cloud7), 2026-12-13 10:18:14

# 0x140429D00 (2r-l7c7)
Same logic and size as retail (174 bytes); 14 bytes differ in register choice only. Retail loads
nQuestRecordId (0x2F0) into ecx and the bit index into rdx; ours uses edx and r8. Same problem as 0x140390F50
(released earlier with this getter). Tried: reading nQuestRecordId after the assert, `/ 8` and `% 8`,
a buffer local with shift-and-1, deriving nQuest from a *16 base. The two struct fields at 0x13/0x14 are the
tree's nState and nInitNo; retail merges the two byte stores into one word store, which ours also does.
