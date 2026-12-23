# PopcornFX range check (lane 16, 2026-12-22)

Method: every direct call and data reference of all 57,146 functions in the filled image (score.Target over build/functions.json).

## The two blocks
| block | functions | open + tried | verified | waiting | marked |
|---|---|---|---|---|---|
| 0x1407E2E00 - 0x140818400 | 645 | 152 | 314 | 24 | 154 |
| 0x140EB0E20 - 0x140ED5F90 (vector maths) | 143 | 138 | 5 | 0 | 0 |
| 0x140ED5F90 - 0x1410E74F0 | 3,936 | 1,690 | 2,011 | 53 | 169 |

- Inside the blocks almost nothing calls out. The callees outside are the compiler's array helpers (0x14061D0E0, 0x140613F70) and about
  a dozen small functions at 0x140932000-0x1409BB1A0 that look like PopcornFX's own inline functions placed with the game's glue code.
- PopcornFX ties: its strings, its memory hooks (0x141DE7260-0x141DE7278 with 0x1407E2F70, 0x1407E3030, 0x1407E2E00) and its invalid
  id 0x141D38140 (the "not found" index of one-member-id: PopcornFX's id class). First block: 382 functions have a direct tie, 519
  are connected to one by calls. Second block: 1,351 and 3,417. The rest have no contrary sign.
- Just outside: 0x1407E2D60 and below is game code; 0x140818480 is protobuf message code (0x140818400 is unclear); 0x140EAF130 and
  below is another library or game code; 0x1410E74F0 is game code (0x1410E7170 and 0x1410E7310 are called only from inside).

So the brief's ranges are a little too wide: 0x140818400-0x140820000 and 0x1410E74F0-0x1410F0000 are game code (160 verified, 69 open).

## Three marked functions that are game code (5881b1d1dc)
- 0x140824450 (12,574 B): deserialises ModelDefinitionComponent (terrain blend, light masks); calls the game's EnTT code.
- 0x1410E7930 (739 B): starts Battle.net ("bgs_client", "Failed to initialize bgs_low.").
- 0x1410FC580 (1,021 B): called only from 0x1410E7930; calls game string code.

## The vector maths block 0x140EB0E20-0x140ED5F90
Evidence holds: PopcornFX. 105 of 143 read constant tables that only PopcornFX code reads; nothing in it calls game code; the only six
functions that refer to it are PopcornFX's (0x140ED9250, its script machine, among them); 0x140EB0F70 reads the invalid id. The other
38 have no link beyond position and shape. mark-vector-block.py marks the 138 unverified ones the way lane 2 did (dry run without --go).
NOT RUN: auto mode blocked the push twice (11:57 and after the go-ahead of 11:57 UTC). It also takes the mark off the three game functions.

## Held, not submitted (in held/)
Twelve key searches 0x14080B7F0-0x14080BF70, all EQUAL; and 0x140EDE1C0, one operand off (its callees also need argument 0, see
../needs-dropped-args/pool-allocators.md). All are PopcornFX.
