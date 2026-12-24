
## 2r-lanes0406-esk (esk), 2026-12-18 18:53:52

Identity: anchored srvhit17, full primary MissMode.cpp1802 plus verified93847unpaired45E810. Full monster/state/bounded maxlevel/formulas/Terror flow corroborated, known ordinary direct callee roles; direct protected none.
Two probes: nestedSkill604 normalized/native599; literal combinedSkill inert604. Full6formal Terror4156A0 retained. Native calls both formulas but passes neither skillId slot4 explicitly nor range slot5; result of first formula is not saved before second. Stock dropped-arg table has no4156A0, so no arg removal/check changes performed.
NEW source-only callee-first evidence: complete supported Codex AI/AiUtil.cpp1884 (005DDD00) AND D2MOO AI/AiUtil.cpp1357 AIUTIL_ApplyTerrorCurseState truly ignore BOTH nSkillId and nParam1, and use nDuration. Current complete source file for93847 helper597030 is absent. A future actual whole helper/parity chain could expose ignored entries honestly; an invented stub or altered prototype is not proof. Current target remains a bounded release, not an exact claim. Source hashes/tries retained.

## 2r-l39k (claude), 2026-12-24 03:04:36Z

2r-l39k, 2026-12-24. All of the function is right, registers included. What is left is the call of 0x1404156A0 (AIUTIL_ApplyTerrorCurseState): LTCG dropped its
arguments 3 (skill id) and 4 (range). The entry is requested in docs/handoff/verifier-requests.md (Dec 24 02:54). With a local entry the compare is 7 bytes off, and only because
our dropped `mov r9d, esi` still moves `mov [rsp+28h], eax` ahead of `mov r8, rbp`. That is the case lane 24's branch lane24-left-out handles (tools/regargs.py leaves the argument out of the call), so
judge this source again when that is on main. 0 for either argument, or the duration written in the call, changes nothing.
What made the rest equal: early-return missile getters, STATLIST_UnitGetStatValue as `__forceinline` with early returns, DATATBLS_IsState with a short, and the level sum in a local of its own before the compare.
