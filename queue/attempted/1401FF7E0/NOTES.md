
## 2r-cl07 (claude), 2026-12-22 13:26:53Z

# 0x1401FF7E0

Result: DIFF, blocked by an unlisted dropped argument. Skill missile ring for units with flag 0x20000000 at +0x128: look up the skill (0x14006CD90) and its missile (0x140200DF0, < 0 or past the missile count in the data tables gives 0), set flag 0x40 at +0x124, velocity = 0x1402E4EE0(missile, level) + the skill formula at +0x16C (0x1402C1610), call 0x1401BB980(unit, unit, missile, -, skill, level, castId +0x12C, velocity), then restore flag 0x40 from the saved flags; returns 1.
Dropped argument: 0x1401BB980 argument 3 (r9, the verified source's unused altMissile) is written at 0x1401BB9AA before any read; this caller (call at 0x1401FF8D7) leaves r9 from the previous call. Not in build/ltcg_dropped_args.json yet, so our `mov r9d, ebp` stays (3 bytes), plus the castId load scheduled after it.
