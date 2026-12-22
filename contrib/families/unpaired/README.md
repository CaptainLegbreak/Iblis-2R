# 93847 sources for functions that had no pair

`likeness.txt` lists 750 open functions with the unpaired 93847 source (refs/d2r93847/unpaired/) whose code, compiled here, is most like theirs
(instruction shapes, registers and numbers masked; made 2026-12-22 by 2r-8osc from all 6,787 unpaired sources that compile). About 325 of them had never
been attempted, most of those the game's skills, quests and AI at 0x1403xxxxx..0x1404Bxxxx, 400 to 2,300 bytes.

From about 0.75 the pair is nearly always the same function. No draft is equal as it stands: the retail build inlines helpers from other files, so
start from the source, move its addresses (build/d2r93847.json "addresses"), and put verified bodies where the original has no call. Below 0.7 take it
as a hint. Check that a function is still open before you claim it.

## helpers/

The bodies this build inlines where 93847's source calls a function, worked out from the disassembly (file name: the 93847 address). Those that a
verified unit used are right as written: target lookup (14048FE20), is-dead (14034C2C0), unit stat (1402F5020), data tables (140300A90) and their counts, state
check (1403351B0), skill lookup (14033DD40), target search around a point (1404327D0), result-flags roll (140437000), frame counter (14043AC90),
attack range (1402153E0), sequence frame (140349530), unit id (14034A330). `D2DamageStrc.inc` is the damage record with its inline list and
callback: use it whenever 93847 has a local D2DamageStrc. 140105470 and 1401A2D90 (base monster id) and 140490300 (missile owner) come from units that
are not equal yet for other reasons.
