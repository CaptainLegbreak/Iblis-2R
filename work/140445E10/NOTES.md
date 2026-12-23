# 140445E10

Run 1 table 0x14164C9F8 (D2Game). Table is the D2Game server skill-handler table, not a C++ vtable; matched neighbours show signature `int(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)`. Neighbour layout: D2Game +0x106 version; D2Unit +0x124 flags/flagEx, +0x100 skill list, +0x38 path, +0x1BD version; skill record from 14006CD90. Slot 27 sits between matched 140445D50 SKILLS_SrvDo027_Teleport (slot 26) and 140445FE0 SKILLS_SrvDo029_ThunderStorm (slot 28). Guess: SKILLS_SrvDo028 server skill handler.
