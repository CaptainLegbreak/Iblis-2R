# Handoff from lane 17 (chat 2r-l17k), 2026-12-23

173 functions submitted, every one an exact unit build. No claims held, nothing unsubmitted that is equal. The new-lane rules are in
AGENTS.md and the project's lane brief; this file only has what this lane found out.

- `lane17/near/`: best sources of the unfinished ones (`.tpl` files have choices written `{{a||b}}`, see `scripts/varyj.py`)
- `lane17/kit/`: generators that build a whole unit round one body (below)
- `lane17/scripts/`: tools. Paths in them point at this lane's sandbox (`/home/user/s`, `/home/user/v`, `/root/s`, image in `/root/image-filled`): change them first.

## The unused-arguments table (build/ltcg_dropped_args.json): this lane's successor owns it

How an entry gets in:
1. A lane finds a call where the image leaves an argument register or slot unset. It asks the coordinator, not this lane.
2. The verifier checks every call site and the callee's body, and says pass or fail.
3. On a pass, the coordinator sends it on with the user's standing yes ("Yes, and from now on", 2026-12-21 22:32 UTC). Without that message attached, wait.
4. Pull. Check the sites and the body yourself: `argchk.sh VA:arg` (arguments count from 0), `gdis.py VA`, `around.py FUNC CALL n`. The body must write the
   register or slot before any read, and no site may set it on purpose. A leftover value at a site is fine.
5. Write a JSON file `{"0x000000014...": {"dropped": [n], "sites": k, "evidence": "..."}}` and run `entries.sh FILE "subject" "body"`. It refuses a dirty tree,
   only adds lines, commits and pushes. A CRLF-only change in a scan script of another chat counts as dirty: `git update-index --assume-unchanged` it.
6. Read the entry back from origin/main, list it in the project's unused-arguments-added.md and in the lane brief, and report the commit.

Say in the evidence when the callee isn't recorded yet: its own definition then has to declare the argument.

Last added here: e687e79be7 (0x140905E20 arg 0 for 0x1409061D0, 0x140C2B320 arg 0 for 0x140C3D3B0; neither callee is recorded), 03de63ca90 (0x140BC6FB0
arg 1, 0x1411223D0 arg 0), 837d7d3aae (0x140FA83E0 arg 3, 0x1410D8970 arg 4), a496057d09 (0x14045AA40 arg 0), f6d7f09f38 (0x140239310 arg 0).

Failed, stay out: 0x14032CE10 arg 6, 0x14101A300 arg 4 (stack), 0x14044CA20 arg 7. Never add: 0x1405C0740, 0x14016F3F0, 0x1406D3570 arg 3, 0x1400D4F90.
In the table but failed, so build nothing on them: 0x14039C240 arg 0, 0x14041EFA0 arg 4 (0x14041CF60 waits on it).
Still waiting for a check: 0x140BEE840 args 4 and 6 look unused, which waits on its caller 0x140BEF180.
Never copy entries over from build/ltcg_proved_args.json or its "partial" pass.

## Near misses

The number counts differing instructions with the dropped-argument setups in it (each FOG_DisplayHalt `lea rdx` is one), so 3 or 4 of them often need nothing.

| Function | Count | What is left |
|---|---|---|
| 0x140456710 | 4 | the zero for the callback member is made two instructions too late; about 400 orders of the member writes and five constructors tried |
| 0x140457490 | 7 | the record's calc is loaded before two other loads, the image has it after them; 400 orders tried |
| 0x140453AD0 | 13 | the skill id (stack argument) is loaded at the top; the image loads it after the alive checks |
| 0x14044DB60 Cloak of Shadows | 30 | order of the arguments in two calls to 0x1402C1610 and in the last call; depends on what is passed for the two unused stack arguments of 0x1403ACFE0 |
| 0x14045EA70 Iron Golem | 38 | only the pet type clamp: the image branches, every source form gives a cmov (about 60 tried). Same clamp in 0x14045E5B0 and 0x14045F370 |
| 0x14045B670 | 12 | where the stores of tArg.nUnitType and nUnitGUID land |
| 0x140361CF0 | 45 | same code, other registers; the client list loop keeps the count in rax in the image |
| 0x14046E600, 0x140446C30 | 19, 24 | not retried since 0x1404665B0 was solved. Try its two tricks first (next section) |
| 0x14044CD20 | 3 | 4 bytes of padding before a join that is only reached forwards; same in 0x1403399D0, 0x1404849A0, 0x140499580 |
| 0x1404732D0 leap | 12 | rax against rcx for the path in the last SetTargetPoint |
| 0x1403949C0 freeze | 14 | eax/rcx against ecx/rax in the unique-monster test |
| 0x140315500, 0x1403400B0, 0x140393EB0, 0x140394230, 0x140443020 | | registers rotated |
| 0x1403B5EB0 stun | 16 | a null test and a reload after the state test. Its definition must declare argument 1 |
| 0x140663270 (0x140663800, 0x140662CE0) | 15 | std::max picks the other cmov operand; the second read of nEnd comes one block early |
| 0x140941E90 (0x140942700, 0x140943020) | 45 | nMode is loaded once and tested twice in the image |
| 0x140950090, 0x14131EE40 | 4 | bucket pointer in r13; the epilogue's rbx restore comes too early |
| 0x1403BE620 | | waits for the loop padding change in tools/ltcg.py (2552f8b42e) |

Counts of the others in `near/`: 0x14031E6F0 4, 0x140359070 6, 0x1403854F0 10, 0x14094FE10 10, 0x14041D9A0 11, 0x14038D150 47, 0x1403E5340 59. The `.tpl` ones weren't
counted. What I know about them is that registers or load order differ.

## What to do next

1. 0x14046E600 and 0x140446C30, then the other open callers of 0x1403B6880 and 0x1403B4DD0: 0x14046E1E0, 0x14044EB20, 0x14045F7B0, 0x14045D220.
2. Callers of ApplyState (0x1403AEF40): 0x140445FE0, 0x14039B7E0, 0x140456180, 0x1404520A0, 0x140454A90, 0x140471190, 0x14047E0D0.
   `kit/at/ck.py VA BODY.txt OUT.tpl` puts a body into a unit with the types and helpers of that family; `clean.py` then drops what the unit doesn't use and
   `notes.py` adds verified names and the `iblis: differs` notes.
3. 0x14048F8D0, 0x1404639B0, 0x14039E390, 0x140490340, 0x140493780, 0x14044FA30, 0x1403B1AA0, 0x14031C3A0, 0x14035CBC0, 0x14045D1A0, 0x140458F80: not started.
4. Look-alike groups with number N % 9 == 7 in lane 14's list: 124, 196, 214, 313, 268, 286 and the PopcornFX ones 7, 43, 52, 106. Group 16 belongs to 2r-iyeu.
5. The lock loops still open are listed in the project's d2r/lane17/README.md, with the atomic form that solved eleven of them.

`kit/ig/gk.py` does the same for summoned pets, with the bodies of the callees that get a local's address. `kit/ai/` is the unit of 0x140441530.
