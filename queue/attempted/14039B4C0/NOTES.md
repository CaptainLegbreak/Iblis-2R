
## 2r-l36k (claude), 2026-12-23 22:30:38Z

# 0x14039B4C0 notes (2r-l36k)

Attacker stats on a hit: stat 115 (ignore target defense, call) zeroes *pDefense against a plain monster (not
unique/champion by MonsterData+0x1A & 0xA, not a MonStats 0x3C & 0x40 boss, not a hireling); stat 116 (inlined
StatsEx GetTotalStatValue with the D2_ASSERT) cuts defense by a clamped percent through DATATBLS_ApplyRatio(.., 100),
halved against players, bosses, flag-2 monsters and hirelings; stat 123 (call) adds to *pToHit against demons
(0x3D & 0x20); stat 124 (inlined) against undead (0x3D & 8 or 0x10).
Signature: (pAttacker, pDefender, int* pToHit, int* pDefense).

candidate.cpp (best, about 156 differing lines) has all the logic. What is left:
- rbp and rsi swap roles (the zero register and the stat value).
- The flag-2 check before the hireling test: the original re-tests `type == 1` on the null MonsterData path;
  eight forms of MONSTERUNIQUE_CheckMonTypeFlag here never re-test.
- ApplyRatio: the original keeps the value in r8 and the percent in r9 (`movsxd rax, r9d; mov rcx, r8; imul rcx, rax`).
- Undead: the original tests 8 and 0x10 separately on one movzx; every form here merges them into `test byte, 0x18`
  (helper calls, shifts, != 0, bitfields).
