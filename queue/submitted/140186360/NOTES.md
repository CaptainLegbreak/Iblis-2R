# 140186360

## Round 30 slot selection

- Ranked list rank 22, table 0x0000000141628858 section .rdata family D2Client.
- Slot index 106 VA 0x0000000140186360 size 409.
- Nearest matched slot 107 VA 0X00000001401BB7B0 size 474 gap 15.8924%.
- Read matched slots in the same table for the name and arguments, and read the nearest matched neighbour source for style, before building.
- Five attempts maximum. run_match.py forwards --scratch and a scratch call records nothing.
- If EQUAL, stop and audit source before submission: same register set on entry, same byte/mask setup, same default values.


## Round 30 pre-build facts

- Table 0x141628858 matched slots around 106: slot 102 is short helper 1401BDDF0; slot 107 is 1401BB7B0 sub_00000001401BB7B0 (missile volley, same Unit/SkillsTxt/SkillList style); slot 108 is 1401BEB80. Matched neighbour 1401BB7B0 uses `Version(Unit*)`, `sub_0000000140067390(version, id)`, `sub_000000014028D240(version, Object*, calc, id, level)` and Unit+0x100 skills.
- Target reads unit+0x1bd version, record+0x24 flag 0x40, searches Unit+0x100 skill list for skill id and ownerGUID +0x44 == -1, reads record+0x180 range calc and skill+0x34 cooldown, clamps calc to >=5 and multiplies by 40, compares g_141D22448+8 count, checks record+0x25 bit 0/room mode list {1,0x28,0x4b,0x6e,0x74}, toggles Unit+0x128 bit 0x20000000 around sub_0000000140182F20(unit,id,level,0,true), then stores g+8 into skill+0x34 and returns 1. Callee signatures copied from 1401BB7B0 and 140183300; UNITS_GetRoom from matched 140237CA0.

## Round 30 result

- Target: 409 bytes, 112 instructions, 3 unwind entries.
- Best: **EQUAL**, 409/409 bytes, 112/112 instructions after 1 LTCG dropped-argument setup removal (raw candidate 416 bytes, 113 instructions), 3 unwind entries, with 1 LTCG dropped-argument setup removed: +0x182 `lea rdx,[rip]` (arg 2 of FOG_DisplayHalt). Real attempts: 3 (initial DIFF 401, v2 DIFF 416, final EQUAL).
- Guessed name: `sub_0000000140186360` (D2Client skill cooldown/execute handler).
- Source audit before submission: entry arguments match (rcx unit, edx skill id, r8d level); prologue saves rbp/rsi/r12/r14/r15 with same 3 unwind entries; version+record flag 0x40 test; skill-list loop matches skill id and ownerGUID +0x44 == -1; calc clamp max(calc,5)*40 and unsigned round formula match; record+0x25 bit 0 and room mode set {1,0x28,0x4b,0x67,0x6d} match; secondaryFlags +0x128 bit 0x20000000 set/clear around sub_140182F20 match; skill+0x34 updated from g_141D22448+8. Bytes equal.
