# 1403B0DD0

Run 1 table 0x14164C9F8 (D2Game), slot 0. Table is the D2Game server skill-handler array in slot/SrvDo order (slot i maps to SKILLS_SrvDo{i+1:03d}); matched slot 2 is 1403B16C0 and slot 3 is 1403B1650, slot 4 is 1403B18B0. Neighbours show signature `int(D2GameStrc*, D2UnitStrc*, int nSkillId, int nSkillLevel)`. Guess: SKILLS_SrvDo001 server skill handler.

Facts from neighbours 1403B16C0/1403B1650/1403B18B0 and BRIEF: D2Game +0x106 version; D2Unit +0x38 path with +0x70 target, +0x88 event/stat list, +0x108 combat, +0x124 flags, +0x12C owner GUID, +0x1BD version; handler signature int(D2GameStrc*, D2UnitStrc*, int nSkillId, int nSkillLevel); D2DamageStrc 0x180 with DamageList at +0x40 and DamageCallbackStorage at +0x158. Codex body SKILLS_SrvDo001_Attack_LeftHandSwing adapted.

Result: EQUAL bytes, 1277/1277 bytes, 3 unwind entries, 326/326 instructions (target 1277 B). Codex body adapted; inline CheckWeapon and STATLIST helpers match the target. Match logs NOT REVIEWED: it drops argument 2 (third slot) of 0x14003AECE0, which is not in build/ltcg_dropped_args.json; submit.py refuses it until the verifier checks that entry. Also named Weapon, STATLIST_UnitGetItemStatOrSkillStatValue, SUNITDMG_GetResultFlags, Release and PLRMODE_BreakDepletedWeapons; D2UnitStrc uses stats at +0x88 and unsigned int dwOwnerGUID at +0x12C.
