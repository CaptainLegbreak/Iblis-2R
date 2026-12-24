
## 2r-l36k (claude), 2026-12-24 02:55:25Z

# 0x1403707E0 notes (2r-l36k)

Opens a townsperson's hire screen for a client (pGame, pClient, pNpc): table row from g_00000001418FFAE0 by class id
(bMercenaries +7, quest +0x10, level +0x11), quest check through 0x1402C4E80 and the quest bit, else the level check
through 0x140370C00(pGame, pNpc, level < row level); then packet 0x4F, the npc record from pClient->pGame (fill it
with 0x14036FC30 when it has no mercs), the hireling row from 0x14026DF10, and packet 0x4E for each merc available
and not hired. Pieces copied from 0x140377780, 0x1402C2120 and 0x14033EC00.

candidate.cpp (best, about 128 differing lines) has all of it. What mattered: GetPlayer as __forceinline, the class
id as `unsigned int nClassId = -1; if (p) nClassId = ...`, the table search on an int id, `// iblis: std:c++17`, the
quest bit index held in a one-member struct (a plain int is 149). Left: home-slot use (the original puts the packet
in rcx's home slot and saves rsi and rbx in rdx's and r8's), and rcx/rdx/r8/r9 roles in the two table searches.
walk.py 2 x 300 s.
