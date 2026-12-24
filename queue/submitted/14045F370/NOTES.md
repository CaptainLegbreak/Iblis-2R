# 14045F370

Run 1 table 0x14164C9F8 (D2Game), slot 57. Slot i maps to SKILLS_SrvDo{i+1:03d}; nearest matched slot 58 is 14045B670 (size 771, within 30% of target size 1083). Signature in this table is `int(D2GameStrc*, D2UnitStrc*, int nSkillId, int nSkillLevel)`. Guess: SKILLS_SrvDo058 server skill handler.

Facts from neighbour 14045B670: D2Game +0x106 nItemsTxtVersion; D2Unit +0x38 path with +0x70 target, +0x88 stats, +0x100 skills, +0x124 flagEx, +0x130 node, +0x1bd tableIndex; skills record 14006CD90; tables g_aDataTables with +0x1300 pet count; Codex reference SKILLS_SrvDo058_Revive (SkillNec.cpp).

Result: 5 match tries (1 rejected marker, 3 DIFF, 1 compile error). Best DIFF 1088/1083 bytes, 273/273 instructions. Blocker: target spills the skill record and keeps nSkillId in r13 with pGame in rsi and pUnit in rbp; per-unit build keeps the record in r13 and nSkillId in r15, adding an early r15 save and shifting register allocation.
