# 140453050

Run 1 table 0x14164C9F8 (D2Game), slot 157. Slot i maps to SKILLS_SrvDo{i+1:03d}; nearest matched slot 156 is 140451500 (size 723, within 30% of target size 709). Signature in this table is `int(D2GameStrc*, D2UnitStrc*, int nSkillId, int nSkillLevel)`. Guess: SKILLS_SrvDo158 server skill handler.

Facts from matched 140451500: D2Game +0x106 version; D2Unit +0x38 path with +0x70 target, +0x124 flagEx, +0x12C owner GUID, +0x100 skill list; g_aDataTables +0x1160 missile count; D2SkillsTxt from 14006CD90 with state at +0xa0; D2MonsterData/AiControl owner helpers from 140339C50/DC0; allocator g_141D0B100 Free slot +0x20.

Result: 5 match attempts, best DIFF; target 709 bytes, 191 instructions. Best raw candidate 715/709 bytes (694/709 after 3 LTCG dropped-argument removals) and 188/191 instructions in attempt 1; attempt 5 source is 727 raw bytes / 706 stripped, 191 instructions. Remaining gaps: target has a redundant second pMonsterData null test and a mov rbx,rdi before LeaveOwner, plus different register choice for the pControl pointer.
