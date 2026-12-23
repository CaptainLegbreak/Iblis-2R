
## 2r-l32k (claude), 2026-12-23 21:41:49Z

# 0x14020E250 SKILLDESC_AddAttackInfo (chat 2r-l32k)

best.cpp is byte-equal once argument 4 (the fifth, stack slot [rsp+0x20]) of 0x14020D6D0 is in
build/ltcg_dropped_args.json: checked with a local entry, match.py says EQUAL (490 bytes).
Evidence for the entry: 0x14020D6D0 has two direct call sites, 0x14020E250 and 0x14020F257 (in 0x14020EF70); neither
stores [rsp+0x20] before the call (both store +0x28, +0x30, +0x38), and the callee (frame 6 pushes + 0x78) reads
[rsp+0xd8], [rsp+0xe0] and [rsp+0xe8] but never [rsp+0xd0], its fifth argument. Codex passes 0 there
(SKILLDESC_AddPhysDamage(pUnit, wszText, nSkillId, 0, nSkillLevel, 0)).
Shape: D2R returns void; mode byte 1 takes the classic path (inlined SKILLDESC_GetElemDamage without its color, then
0x140204740 with label 0x10A0); otherwise the element's length (one call per case), 0x14020D620, 0x14020D6D0 and the
to-hit line, all inlined as in Codex.
