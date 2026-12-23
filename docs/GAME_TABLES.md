# Where the numbered game functions are

`docs/game_tables.csv` lists the addresses of the skill, missile and AI functions the data tables call by number (skills.txt
`srvdofunc`, missiles.txt `pSrvDoFunc`, monai.txt's order). Taken from the image on 2026-12-23; the `state` column is of that day.

| Table | Address | Entries | Verified | Tried | Untried | KB open |
|---|---|---:|---:|---:|---:|---:|
| Skill start (`srvstfunc`) | 0x14164C710 | 70 | 53 | 13 | 4 | 13 |
| Skill do (`srvdofunc`) | 0x14164C9F0 | 171 | 95 | 47 | 29 | 75 |
| Missile do (`pSrvDoFunc`) | 0x14164D980 | 45 | 12 | 28 | 5 | 20 |
| Missile hit (`pSrvHitFunc`) | 0x14164DB40 | 60 | 34 | 17 | 9 | 19 |
| Monster AI | see below | 133 listed | 49 | 13 | 71 | 102 |

Function *n* is at table + 8 × *n*. `basis` is `table` for these four: the number is certain, the name comes from the verified or
best source and may be missing. Some functions fill two numbers (skill do 95 and 152, 24 and 40 in the missile table).

## The AIs

Their table sits in `.data`, which is blank in our image, so it can't be read. They were found another way: nothing in the
code or `.rdata` points to them, and 161 such functions lie together at 0x140483000 to 0x1404BE000. They follow the AI number. Each was
matched to Iblis-Codex's by that order, by which monstats settings (`aip1` to `aip8`) it reads, and by its constants; names
earlier attempts had noted served as fixed points.

- `good` (71): settings and constants fit, or an earlier source names the same AI.
- `unsure` (24): placed by order alone or with a poor fit. Check before using the name.
- `not placed` (38): in the same range, with no 1.14d AI assigned. Some are new in D2R, some are idle or town AIs.

The range before 0x14048F000 (28 more functions) isn't listed. An AI that other code also calls is missing from the search:
Andariel, Npc, NecroPet and the Uber versions, among others.

Read and confirmed by hand: Vampire (0x14049D430) keeps 1.14d's 75 and 33 % life marks; AbyssKnight (0x1404A83D0) reads its
life, then `aip1`, then `aip2`. Both get the life from 0x140281450, 1.14d's `UNITS_GetCurrentLifePercentage`.

To work one: `claim.py --va <VA>`, with the Codex body of the named AI beside the brief.
