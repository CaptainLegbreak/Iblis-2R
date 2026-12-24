# 140186050

## Round 32 slot selection

- Ranked list rank 32, table 0x0000000141628858 section .rdata family D2Client.
- Slot index 105 VA 0x0000000140186050 size 606.
- Nearest matched slot 107 VA 0X00000001401BB7B0 size 474 gap 21.7822%.
- Read matched slots in the same table for the name and arguments, and read the nearest matched neighbour source for style, before building.
- Five attempts maximum. run_match.py forwards --scratch and a scratch call records nothing.
- If a DIFF lands within 2 bytes with equal instruction count, try the operand-pairing fix from work/scan/NOTES.md before stopping.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.

## Round 32 pre-build facts

- Matched slots in table 0x141628858: slot 102 1401BDDF0, slot 107 1401BB7B0, slot 108 1401BEB80; slot 106 140186360 is now also matched. Nearest matched neighbour 1401BB7B0 and matched 1401BEB80/140186360 share the D2Client skill handler style with Version -> record 140067390 -> Unit+0x1BD -> Evaluate 14028D240.
- Target 140186050 reads record+0x140 short missileA, checks Count(version)=g_aDataTables[v].pDataTables->missileCount at +0x1160, calls 140180A70(unit,&x,&y), computes range from record+0x190 calc0 via 14028D240, builds D2MissileStrc {flags=0x8020, owner=origin=unit, missile, targetX/Y, skill, level, range=max(calc,1)} and calls 140110210(&missile,0).
- Tail: if unit != sub_14006B290(g_PlayerIndex), inline CheckState(unit,216) (types 0/1/3, states>216, stats flags<0, state bit 0x1000000 at stats+0xB48); if pAnimSeq (+0x40) then AnimationFrame(unit,8) and nFrameCountPrecise=0x700, else nCurrentFramePrecise=((current>>8)-2)<<8 and nPreviousFramePrecise=current. Return 1.
- Style/helpers copied from matched neighbours 1401B8420, 1401BB7B0, 1401BEB80, 140185CE0 and 1401BF8F0; struct offsets from D2R Structs.h.

## Round 32 result

- Guessed name: `sub_0000000140186050`.
- Target: 606 bytes, 158 instructions.
- Best: **EQUAL**, 606/606 bytes, 158/158 instructions after 2 LTCG dropped-argument setup removals (`+0x228 lea rdx,[rip]` and `+0x24e lea rdx,[rip]`, arg 2 of FOG_DisplayHalt). One real run_match.py attempt logged; scratch calls recorded nothing.
- Final source matches byte-equal with source order flags, missile, owner, origin, skill, level, targetX, targetY, range and `range = nRange < 1 ? 1 : nRange`; tail uses `((nCurrentFramePrecise >> 8) - 2) * 256`.
- Source audit before submission: entry registers match (rcx unit, edx skill id, r8d level); Version null path returns 0; record +0x140 wCltMissileA sign-extended int and checked against GetTables(version)->missileCount; 140180A70 target coords checked; Evaluate record+0x190 calc0; D2MissileStrc zero default with dwFlags=0x8020, pOwner=pOrigin=unit, nMissile, nTargetX/Y, nSkill, nSkillLevel, range max(calc,1); 140110210 second arg zero. Tail checks unit != GetPlayer(g_PlayerIndex), CheckState(216) types 0/1/3 with stateCount>216, stats flags<0 and state bit 0x1000000; pAnimSeq branch writes n4C/n50=(low byte)+0x800 and nFrameCountPrecise=0x700, else writes nCurrent/PreviousFramePrecise=((current>>8)-2)*256. Returns 1. All defaults and masks match; only LTCG-removed dead argument setups differ in source build, recorded in result.json.
