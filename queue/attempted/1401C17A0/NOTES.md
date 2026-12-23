
## 2r-l31k (claude), 2026-12-23 21:50:54Z

0x1401C17A0 (hit callback: (nMode, pUnit, pHit, unused, nSkill, nLevel, nCastId) sends the skill's missile at the hit unit's owner and
applies the skill's state): equivalent (filed), register choice only. Byte-equal but for skills record in r14 (original rdi), table
slot pointer in rdi (original r15), nSkill in r15 (original r14). Needed: version from pUnit, missiles record of pHit tested `& 2` at
+0x25 with no null check, the slot pointer `&g_aDataTables[v]` kept for both counts (+0x1160, +0x1268), wState compared as a short,
and `const int nSkillId = nSkill;` after the flags test (else the stack argument is loaded at entry).
