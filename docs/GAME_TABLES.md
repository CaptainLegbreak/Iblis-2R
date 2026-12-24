# Where the numbered game functions are

`docs/game_tables.csv` lists the addresses of the skill, missile and AI functions the data tables call by number (skills.txt
`srvdofunc`, missiles.txt `pSrvDoFunc`, monai.txt's order). Taken from the image on 2026-12-23; the `state` column is of that day.

| Table | Address | Entries | Verified | Tried | Untried | KB open |
|---|---|---:|---:|---:|---:|---:|
| Skill start (`srvstfunc`) | 0x14164C710 | 70 | 53 | 13 | 4 | 13 |
| Skill do (`srvdofunc`) | 0x14164C9F0 | 171 | 105 | 47 | 19 | 65 |
| Missile do (`pSrvDoFunc`) | 0x14164D980 | 45 | 12 | 29 | 4 | 22 |
| Missile hit (`pSrvHitFunc`) | 0x14164DB40 | 60 | 34 | 17 | 9 | 19 |
| Monster AI | see below | 135 listed | 70 | 24 | 41 | 79 |

Function *n* is at table + 8 × *n*. `basis` is `table` for these four: the number is certain, the name comes from the verified or
best source and may be missing. Some functions fill two numbers (skill do 95 and 152, 24 and 40 in the missile table).

## The AIs

Their table sits in `.data`, which is blank in our image, so it can't be read. They were found another way: nothing in the
code or `.rdata` points to them, and 161 such functions lie together at 0x140483000 to 0x1404BE000. They follow the AI number. Each was
matched to Iblis-Codex's by that order, by which monstats settings (`aip1` to `aip8`) it reads, and by its constants; names
earlier attempts had noted served as fixed points.

- `good` (71): settings and constants fit, or an earlier source names the same AI.
- `unsure` (23): placed by order alone or with a poor fit. Check before using the name.
- `not placed` (39): in the same range, with no 1.14d AI assigned. Some are new in D2R, some are idle or town AIs.

The range before 0x14048F000 (28 more functions) isn't listed but for the two Diablos. An AI that other code also calls is missing from the search:
Andariel, Npc, NecroPet and the Uber versions, among others.

Read and confirmed by hand: Vampire (0x14049D430) keeps 1.14d's 75 and 33 % life marks; AbyssKnight (0x1404A83D0) reads its
life, then `aip1`, then `aip2`. Both get the life from 0x140281450, 1.14d's `UNITS_GetCurrentLifePercentage`.

Corrected after reading the code (2026-12-23, 2r-ai7z): 0x1404A5090 isn't BloodRaven and 0x1404A55B0 isn't GoodNpcRanged. Both are AIs of a
monster with two forms (skill 1 when it appears, skill 2 on itself when a fight is near, timed by `aip3` and `aip4`); the first has an owner and dies
with it. GoodNpcRanged is 0x1404B7550, which also takes a skill and an attack from `aip2` and `aip3`. 0x1404A30D0 isn't Diablo: its body is
Mephisto's (0x1404A2390) with a search for others in front, probably UberMephisto, whose 1.14d body Iblis-Codex doesn't have.

Found by reading them (2026-12-23, 2r-ai7z), basis `read`: Diablo is 0x1404863B0 (his next action is chosen in 0x1404854B0, his target in
0x140485FC0). UberDiablo is 0x1404876F0: Diablo's body, and when neither of the other two Pandemonium bosses is near and few of his demons are,
a chance to spawn monster 711 at a player that 0x1404A2E60 picks. BloodRaven is 0x1404B4560: her command 7 marks her home, she stays within
50 of it, calls her zombies (`Skill1`) more likely with every think, and shoots.

To work one: `claim.py --va <VA>`, with the Codex body of the named AI beside the brief.
