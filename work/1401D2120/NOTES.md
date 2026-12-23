# 1401D2120

Run 3 table 0x141628858 (D2Client). Table is the D2Client skill-handler table; matched neighbours show signature `int(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)`. Unit layout: +0x100 skill list, skill node +0x00 row pointer, +0x44 owner GUID, +0x4C excluded, +0x24 skill id in row, +0x38 level. Slot 43 sits between matched 1401D1950 (slot 42) and matched 1401D2900 (slot 44), both client skill handlers. Guess: client skill handler between them, finding the best skill for an id and applying its effect.

Target size: 652 bytes. Best: 663 bytes / 172 instructions raw (646 bytes after match removes 3 LTCG dropped setups) vs 652 bytes / 168 instructions. Not EQUAL.

Attempts:
1. Four-line source draft (four-line plan) - 687 B DIFF.
2. Base source with flags&2 StopLeap not rechecking flags&0x100 - 663 B DIFF (646 after LTCG strip).
3. Declarations ordered flags, state, version, bUpdated - 663 B DIFF.
4. For-loop highest-skill lookup - 663 B DIFF.
5. Restore best base source - 663 B DIFF.

Blocker: target register allocation uses r14/r13 for nSkillId/nSkillLevel and ebp for nState/zero; unit build uses rbp/r12 for the parameters and r13 for zero. Target also calls sub_1401D1F70 with the 4th pointer in r9 and no r8 setup (LTCG dropped the third argument), but 1401D1F70 is absent from build/ltcg_dropped_args.json, so the unit build emits two extra xor r8d,r8d setups that match cannot strip.
