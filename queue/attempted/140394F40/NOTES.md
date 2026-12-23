
## 2r-l36k (claude), 2026-12-23 21:40:19Z

# 0x140394F40 SUNITDMG_ApplyDamageBonuses (chat 2r-l36k)

Best source: candidate.cpp (logged). Every instruction is there; what is left is register allocation and the frame.

- D2R shape (differs from Codex): STATLIST_UnitGetStatValue (0x140254590) inlined everywhere; `D2_ASSERT(pUnit)` right
  after the bGetStats block (later stat reads drop the null check); flat bonus is stat 111 plus 185 (min) / 186 (max);
  percents are 25, then 18 (passed as min percent), then 17; the roll is sub_140392DD0; the 128 scaling is
  DATATBLS_ApplyRatio inlined, assigned back to nResult (the original keeps it in ecx before `mov eax, ecx`).
- Clamp: `nDamagePercent > -90 ? nDamagePercent : -90` style (original cmovg into a fresh eax).
- Strength/dex bonus: the original keeps 100 in esi across both. Codex's return form for strength and a
  `short nBonus = 100; if (...) nBonus = rec->nDexBonus; return nBonus;` form for dex reproduces that (100 held in a
  register, strength's `mov eax, <reg>`), but our dex block becomes `cmovne r14w, ax` where the original branches
  (`je; movzx esi, ax`), and the 100 register is r14 here, esi there.
- Left: frame 0x50 vs 0x40 (original keeps r12/r14/r15 in the rcx/r8/r9 home slots and the three ints at rsp+0x30..0x38;
  ours puts r14/r15 in new slots), stat111/stat185 registers swapped (r14/r15), nDamagePercent esi vs r14.
- Tried: str/dex in return or variable form (4 combos), nested ifs, int vs short, sum order, folding the bonus sums
  into the calls (worse), one 300 s walk.py run (best 208 smooth score, nothing structural).
