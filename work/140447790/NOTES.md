# 140447790

Run 1 table 0x14164C9F8 (D2Game), slot 32. Slot 32 sits between matched slot31 14045D7F0 (generic unit target flag/drain helper) and matched slot33 140447F90 SKILLS_SrvDo034_TigerStrike_CobraStrike_RoyalStrike. Slot i maps to SrvDo{i+1}, so guess: SKILLS_SrvDo033 server skill handler, same signature `(D2GameStrc*, D2UnitStrc*, int, int)`.

Facts from neighbours: 14045D7F0 uses D2Unit +0x38 path with +0x70 target, +0x124 flagEx; 140447F90 uses g_aDataTables version +0x106, skill record 14006CD90, damage struct 0x180 with callback field, Drain 14039B150 and alloc combat. BRIEF Codex body: SKILLS_SrvDo033_PsychicHammer; target has 3 asserts (two visible direct assert blocks, plus one in the inlined helper path), matches across 8+ callee calls.

Result: 5 attempts, best DIFF 1275/1283 bytes (1254/1283 after 3 LTCG dropped-argument removals). Target has 332 instructions; best candidate instruction count read from candidate.obj. Blocker: target keeps r12 for the skill record, r13 for game, r14 for &game->version, r15 for nLevel and spills the record; per-unit build uses a different register assignment and target has a few extra null/type guards and merged paths.


Round 26 retry: pre-change instruction diff of target (332 ins, 1283 B) vs Round 25 best (325 ins, 1275 B) found seven target instructions absent from the first build:
1-3. three `lea r14,[game+0x106]` version-field pointer computations (at entry and on the two chance branches), where the build loads `[game+0x106]` directly;
4-5. spill/reload of the skill record through `[rsp+0x38]` (store after lookup, reload at 0x7A44), because target reuses r12 for the stat-list pointer during the second STATLIST call;
6. reload of nSkillLevel from `[rsp+0x30]` into r15d at 0x7B08, because target uses r15d for nTargetLevel;
7. `movzx eax,[rax+0x3c]` + `and eax,0x40` in MONSTERS_IsBoss instead of one `test byte ptr [rax+0x3c],0x40`.
Attempt 1 change: rewrote MONSTERS_IsBoss to a null-return plus `return pRecord->nFlags & 0x40;`; local build moved to 1278/1283 bytes and 326/332 instructions.
