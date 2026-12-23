# 140447790

Run 1 table 0x14164C9F8 (D2Game), slot 32. Slot 32 sits between matched slot31 14045D7F0 (generic unit target flag/drain helper) and matched slot33 140447F90 SKILLS_SrvDo034_TigerStrike_CobraStrike_RoyalStrike. Slot i maps to SrvDo{i+1}, so guess: SKILLS_SrvDo033 server skill handler, same signature `(D2GameStrc*, D2UnitStrc*, int, int)`.

Facts from neighbours: 14045D7F0 uses D2Unit +0x38 path with +0x70 target, +0x124 flagEx; 140447F90 uses g_aDataTables version +0x106, skill record 14006CD90, damage struct 0x180 with callback field, Drain 14039B150 and alloc combat. BRIEF Codex body: SKILLS_SrvDo033_PsychicHammer; target has 3 asserts (two visible direct assert blocks, plus one in the inlined helper path), matches across 8+ callee calls.

Result: 5 attempts, best DIFF 1275/1283 bytes (1254/1283 after 3 LTCG dropped-argument removals). Target has 332 instructions; best candidate instruction count read from candidate.obj. Blocker: target keeps r12 for the skill record, r13 for game, r14 for &game->version, r15 for nLevel and spills the record; per-unit build uses a different register assignment and target has a few extra null/type guards and merged paths.
