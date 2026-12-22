# 93847 sources for functions that had no pair

`likeness.txt` lists 750 open functions with the unpaired 93847 source (refs/d2r93847/unpaired/) whose code, compiled here, is most like theirs
(instruction shapes, registers and numbers masked; made 2026-12-22 by 2r-8osc from all 6,787 unpaired sources that compile). About 325 of them had never
been attempted, most of those the game's skills, quests and AI at 0x1403xxxxx..0x1404Bxxxx, 400 to 2,300 bytes.

From about 0.75 the pair is nearly always the same function. No draft is equal as it stands: the retail build inlines helpers from other files, so
start from the source, move its addresses (build/d2r93847.json "addresses"), and put verified bodies where the original has no call. Below 0.7 take it
as a hint. Check that a function is still open before you claim it.
