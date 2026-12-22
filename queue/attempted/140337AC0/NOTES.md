
## 2r-8hy5 (claude), 2026-12-22 19:21:39Z

# 140337AC0 blocked: needs an LTCG dropped-argument entry for 0x14029A430 (args 4 and 6)

Builds act nAct of a game: version (+0x106) asserted 1..3, town level from the data tables (+0x100, 0x8C-byte
records, int at +0) -> 0x14023BED0(version, act, seed +0x12C, null, game, difficulty +0x104, town level, 0, 0) into
acts (+0x190)[act]; for act II finds quest 10 in the quest list (+0x21D8, next +0x310) and, when `deferred` is set,
calls 0x14029A4E0(version, acts[1]) and sets started=1/deferred=0 with one word store; asserts the act and, for act II
with drlg +0x34 == 0, calls 0x14029A430(version, act, null, ?, 0.5f, ?).
Blocker: the original sets neither r9 nor the 6th stack slot for 0x14029A430 (its verified body leaves both int
parameters unnamed and unused, so LTCG dropped them). build/ltcg_dropped_args.json has no entry for 0x14029A430, and
the tools remove only the FOG_DisplayHalt setups. With that entry, the rest is close (work/140337AC0/candidate.cpp):
the two trailing zero qword arguments of 0x14023BED0 are immediates in ours and an `xor eax,eax` register in the
original (tried a named null local and integer types).
