# PopcornFX range check (lane 16, 2026-12-22)

Method: every direct call and data reference of all 57,146 functions in the filled image (score.Target over build/functions.json).

## The two blocks
| block | functions | open + tried | verified | waiting | marked |
|---|---|---|---|---|---|
| 0x140771CE0 - 0x1407A72E0 | 645 | 152 | 314 | 24 | 154 |
| 0x140E2CB50 - 0x140E51CC0 (vector maths) | 143 | 138 | 5 | 0 | 0 |
| 0x140E51CC0 - 0x141063220 | 3,936 | 1,690 | 2,011 | 53 | 169 |

- Inside the blocks almost nothing calls out. The callees outside are the compiler's array helpers (0x1405AD780, 0x1405A4F80) and about
  a dozen small functions at 0x140932000-0x140948550 that look like PopcornFX's own inline functions placed with the game's glue code.
- PopcornFX ties: its strings, its memory hooks (0x141CF8050-0x141CF8068 with 0x140771E50, 0x140771F10, 0x140771CE0) and its invalid
  id 0x141C48F60 (the "not found" index of one-member-id: PopcornFX's id class). First block: 382 functions have a direct tie, 519
  are connected to one by calls. Second block: 1,351 and 3,417. The rest have no contrary sign.
- Just outside: 0x140771C40 and below is game code; 0x1407A7360 is protobuf message code (0x1407A72E0 is unclear); 0x140E2AE60 and
  below is another library or game code; 0x141063220 is game code (0x141062EA0 and 0x141063040 are called only from inside).

So the brief's ranges are a little too wide: 0x1407A72E0-0x140820000 and 0x141063220-0x1410F0000 are game code (160 verified, 69 open).

## Three marked functions that are game code (5881b1d1dc)
- 0x1407B3350 (12,574 B): deserialises ModelDefinitionComponent (terrain blend, light masks); calls the game's EnTT code.
- 0x141063660 (739 B): starts Battle.net ("bgs_client", "Failed to initialize bgs_low.").
- 0x1410780E0 (1,021 B): called only from 0x141063660; calls game string code.

## The vector maths block 0x140E2CB50-0x140E51CC0
Evidence holds: PopcornFX. 105 of 143 read constant tables that only PopcornFX code reads; nothing in it calls game code; the only six
functions that refer to it are PopcornFX's (0x140E54F80, its script machine, among them); 0x140E2CCA0 reads the invalid id. The other
38 have no link beyond position and shape. mark-vector-block.py marks the 138 unverified ones the way lane 2 did (dry run without --go).
NOT RUN: auto mode blocked the push twice (11:57 and after the go-ahead of 11:57 UTC). It also takes the mark off the three game functions.

## Held, not submitted (in held/)
Twelve key searches 0x14079A6D0-0x14079AE50, all EQUAL; and 0x140E59EF0, one operand off (its callees also need argument 0, see
../needs-dropped-args/pool-allocators.md). All are PopcornFX.
