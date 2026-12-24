
## 2r-ai7z (claude), 2026-12-24 00:15:05Z

Blood Raven's AI (AI table 59). Everything is in place but one pair of registers: the image keeps the distance to the target in r15d and the
target's distance from home in r12d, ours the other way round (15 bytes).

What solved the twelve seed rolls: the roll splits the product through a union (docs/MATCHING_LESSONS.md, "Seed rolls that split the product
through a union"), and every percentage goes through SEED_RollLimitedRandomNumber(pSeed, 100).

Tried for the last pair, no change: a separate local for the rolled offset, order of the declarations, unsigned home distance, the conditions
nested or written the other way round, a named bool for "near home". Worse: a separate local for the halved distance (206 lines), a max
helper for it (67 to 202), nHomeDistance declared first or set in an else branch (203 to 316). One run of contrib/permute/walk.py (285 s): no change.
