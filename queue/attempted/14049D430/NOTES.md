
## 2r-ai7z (claude), 2026-12-23 20:23:25Z

# 0x14049D430: AITHINK_Fn028_Vampire (AI `Vampire`)

candidate.cpp holds the whole AI. Everything up to +0x5E0 equals the original; only the block for a target in range but not in
melee (`nDistance < aip3`) still differs, in registers and in what those let the compiler merge.

What the source needed:
- The 1.14d body (Iblis-Codex `AITHINK_Fn028_Vampire`) is right line for line.
- The four "bolt 1 or bolt 4, 50/50" sites aren't one shape. While being hit, and in the retreat: `if (roll < 50) { UseSkill; return; } UseSkill; return;`
  (arguments set before the compare, two calls). In melee and in the 75 % branch: `if / else`, then `return` (one call).
- Speed bonus: `n = n > 0 ? n : 0; int nBonus = 120; if (n < 120) nBonus = n;` (edx = 120, cmovl). min/max, `?:` and std::min pick eax.
- Both "random path or idle" ends: `if (roll < N) { walk; return; } idle(10); return;`.
- The roll against aip2 in the open block goes through the unit (`AI_RollPercentage(pUnit)`), the others through pSeed: that alone fixed the
  r9/r10/r11 choice in the first two skill rolls there.

What is left (+0x5FA on):
- 75 % roll: original `imul r9; ... mov r8d,r9d; mov ecx,r9d; imul r10,r8`, ours computes it in rcx and keeps r8d for the percentage.
- So our 50 % roll ends in ecx, like the one in melee, and the compiler merges both. The original has the melee one written out
  (`mul ecx; cmp ecx,32h; jge; movzx r8d; movzx eax; jmp`) and the other in r10d.
- `nDistance < 9` roll: `SEED_RollLimitedRandomNumber(pSeed, 100)` gives r9/r8 as in the original (this candidate), but swaps two
  stores and makes the next roll reload nHighSeed; a plain roll gives rcx. The original has r9 and no reload.

Tried without getting closer: each roll through 10 helpers (add order, store order, int/unsigned/64-bit return, limited, by unit), one at a time and
in pairs for the last seven; the 75 % branch as if/else, early return, inverted, a named roll and a goto; the bolt choice as an inline function;
contrib/permute/walk.py for 300 s.
