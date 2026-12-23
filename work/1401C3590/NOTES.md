# 1401C3590

Run 3 table 0x141628858 (D2Client). Client skill-handler table; matched neighbours 1401C2FA0 SKILLS_CastMissileBurst and 1401C3840 ring missile caster use signature `(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)`. Unit layout: +0x38 path, +0x1BD version; tables g_aDataTables +0x1160 missile count; skill record from 14006CD90, missile row from 1400DD730. Slot 53 sits between 1401C2FA0 (slot 52) and 1401C3840 (slot 54). Guess: client skill missile-cast handler.


Attempt table (target 590 bytes, 138 instructions):
1. Initial source from neighbor layout (unsigned compare, bts 0x8000): 595 bytes, DIFF.
2. Added 0x8000, swapped nX/nY: 597 bytes, DIFF.
3. Reverted to 0x8000 bit-or and nX/nY: 595 bytes, DIFF (best).
4. volatile nLevel to force home-slot spill: 598 bytes, DIFF.
5. DirectionTo helper wrapper accidentally became recursive (bad edit): 257 bytes, DIFF.

Best source is restored in candidate.cpp and best.cpp: 595/590 bytes, 140/138 instructions. Blocker: target saves nLevel in its incoming home slot and uses r12 for Y, with shrink-wrapped saves; per-unit build keeps nLevel in r12 and swaps the x/y home slots, changing the prologue and stack layout.
