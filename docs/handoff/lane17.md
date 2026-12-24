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

Last added here: e687e79be7 (0x140894810 arg 0 for 0x140894BC0, 0x140BB0430 arg 0 for 0x140BC1F80; neither callee is recorded), 03de63ca90 (0x140B4CB40
arg 1, 0x14109DCA0 arg 0), 837d7d3aae (0x140F240B0 arg 3, 0x1410546A0 arg 4), a496057d09 (0x14040F240 arg 0), f6d7f09f38 (0x1401F4660 arg 0).

Failed, stay out: 0x1402E3B40 arg 6, 0x140F96030 arg 4 (stack), 0x140401410 arg 7. Never add: 0x140551CD0, 0x140140CC0, 0x1406637F0 arg 3, 0x1400BD800.
In the table but failed, so build nothing on them: 0x140350D20 arg 0, 0x1403C69D0 arg 4 (0x1403C4970 waits on it).
Still waiting for a check: 0x140B73C50 args 4 and 6 look unused, which waits on its caller 0x140B74590.
Never copy entries over from build/ltcg_proved_args.json or its "partial" pass.

## Near misses

The number counts differing instructions with the dropped-argument setups in it (each FOG_DisplayHalt `lea rdx` is one), so 3 or 4 of them often need nothing.

| Function | Count | What is left |
|---|---|---|
| 0x14040AF10 | 4 | the zero for the callback member is made two instructions too late; about 400 orders of the member writes and five constructors tried |
| 0x14040BC90 | 7 | the record's calc is loaded before two other loads, the image has it after them; 400 orders tried |
| 0x1404082E0 | 13 | the skill id (stack argument) is loaded at the top; the image loads it after the alive checks |
| 0x140402550 Cloak of Shadows | 30 | order of the arguments in two calls to 0x14028D240 and in the last call; depends on what is passed for the two unused stack arguments of 0x1403612D0 |
| 0x140413330 Iron Golem | 38 | only the pet type clamp: the image branches, every source form gives a cmov (about 60 tried). Same clamp in 0x140412E70 and 0x140413C30 |
| 0x14040FEA0 | 12 | where the stores of tArg.nUnitType and nUnitGUID land |
| 0x1403168C0 | 45 | same code, other registers; the client list loop keeps the count in rax in the image |
| 0x140422E80, 0x1403FB620 | 19, 24 | not retried since 0x14041AE50 was solved. Try its two tricks first (next section) |
| 0x140401710 | 3 | 4 bytes of padding before a join that is only reached forwards; same in 0x1402EEF70, 0x140439300, 0x14044DCA0 |
| 0x140427C00 leap | 12 | rax against rcx for the path in the last SetTargetPoint |
| 0x140349420 freeze | 14 | eax/rcx against ecx/rax in the unique-monster test |
| 0x1402CC510, 0x1403400B0, 0x140348930, 0x140348CB0, 0x1403F79D0 | | registers rotated |
| 0x14036A180 stun | 16 | a null test and a reload after the state test. Its definition must declare argument 1 |
| 0x1405F3930 (0x1405F3EC0, 0x1405F33A0) | 15 | std::max picks the other cmov operand; the second read of nEnd comes one block early |
| 0x1408D0560 (0x1408D0DD0, 0x1408D16F0) | 45 | nMode is loaded once and tested twice in the image |
| 0x1408DE760, 0x141298890 | 4 | bucket pointer in r13; the epilogue's rbx restore comes too early |
| 0x140372930 | | waits for the loop padding change in tools/ltcg.py (2552f8b42e) |

Counts of the others in `near/`: 0x1402D4C00 4, 0x14030DDD0 6, 0x140339C80 10, 0x1408DE4E0 10, 0x1403C53B0 11, 0x140341D30 47, 0x14038CDA0 59. The `.tpl` ones weren't
counted. What I know about them is that registers or load order differ.

## What to do next

1. 0x140422E80 and 0x1403FB620, then the other open callers of 0x14036AB50 and 0x1403690A0: 0x140422A80, 0x140403510, 0x140414070, 0x140411AD0.
2. Callers of ApplyState (0x140363230): 0x1403FA9D0, 0x1403502C0, 0x14040A980, 0x140406A90, 0x1404092A0, 0x140425A00, 0x140432A30.
   `kit/at/ck.py VA BODY.txt OUT.tpl` puts a body into a unit with the types and helpers of that family; `clean.py` then drops what the unit doesn't use and
   `notes.py` adds verified names and the `iblis: differs` notes.
3. 0x14048F8D0, 0x140418220, 0x140352E70, 0x140444A80, 0x140447EB0, 0x140404410, 0x140365D70, 0x1402D2910, 0x140311970, 0x14045D1A0, 0x140458F80: not started.
4. Look-alike groups with number N % 9 == 7 in lane 14's list: 124, 196, 214, 313, 268, 286 and the PopcornFX ones 7, 43, 52, 106. Group 16 belongs to 2r-iyeu.
5. The lock loops still open are listed in the project's d2r/lane17/README.md, with the atomic form that solved eleven of them.

`kit/ig/gk.py` does the same for summoned pets, with the bodies of the callees that get a local's address. `kit/ai/` is the unit of 0x1403F5EB0.
