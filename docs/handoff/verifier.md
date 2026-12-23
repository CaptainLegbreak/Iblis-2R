# Verifier handoff, Dec 23 2026, 09:15 UTC

For a chat that has seen none of this work. The verifier judges every submission before it's recorded. A recorded match can't be
undone, so when in doubt hold it and ask the coordinator. Everything here was true when written: check it again before you rely on it.
Copies: this file is docs/handoff/verifier.md in the repo and d2r/handoff/verifier.md in the shared folder. The scripts, tests and
state files are in docs/handoff/verifier/ and, with the caches, in d2r/verifier/. The dated log is d2r/handoff/verifier-history.md.

## 1. Where things stand
- Checking is STOPPED since 05:36 UTC. Nothing is half recorded. The last batch is a9705dcf5c.
- Board: 39,557 verified, 35.47% of all code, 42.70% of game code. About 185 submissions wait.
- One verify loop may record at a time. The old one is gone with its container.

## 2. First steps
1. Put scripts/ in /home/claude/scripts, registry_never.txt in d2r/verifier/, and the state files (state/ in the repo) (reviewed_guard.txt, approved_args.json, refused_args.json, back_vas.json,
   hold_vas.json, steer_ok.json, hs_ok.json, held_all.json, after_vas.json) in /home/claude. `touch /home/claude/OK_PGO2 /home/claude/OK_ROOM`.
   Without those two, matches that use long accepted passes are held.
2. Clones: /home/claude/iblis-2r (the loop's own, nothing else runs there) and /tmp/boardrepo (reading, counts, reviews).
   Put d2r/verifier/member_probes_new.json at build/.member_probes.json in the loop's clone, or the first batch is slow.
3. Toolchain: tools/setup.py, compiler 19.28.29924 under Wine, prefix /root/.wine-iblis, name "claude" in ~/.iblis-2r.json.
   The image is d2r/d2r95032-filled.7z, unpacked to /home/claude/image_filled/d2r95032.pe. Never put it in the repo.
4. Accept the shared tools (section 4), then start.

## 3. The loop, exact commands
- Take a reviewed state:  `cd /tmp/boardrepo; git fetch -q; git reset -q --hard origin/main; bash /home/claude/scripts/accept.sh COMMIT`
- Start or restart:       `bash /home/claude/scripts/restart.sh` (cleans the clone, refuses if a guarded file isn't reviewed or a loop runs)
- Watch a batch:          `bash /home/claude/scripts/look.sh 100 6` (log, unreviewed files, table entries without a pass, holds, board)
- Counts only:            `python3 -I /home/claude/scripts/counts.py /tmp/boardrepo`
- verify_loop.sh pulls, compares the guarded files with reviewed_guard.txt and stops itself (/home/claude/STOPPED) when they differ. Else it
  runs verify_safe_hold.py on up to 200 submissions, lowest address first, 4 jobs, and that pushes the batch. It sleeps 180 s when idle.
- verify_safe_hold.py compiles each source once, decides hold or send back by the rules in section 5, and hands the rest to tools/verify.py.
  Why something is held: /home/claude/held_now.json.
- To send one back: back_vas.json, {"VA": [sha256 of candidate.cpp, note for the author]}. To clear a held one: steer_ok.json, {"VA": sha256}.
  A new source for the same address is judged afresh.
- TMPDIR must be unset (`env -u TMPDIR`). Use `python3 -I`. Only match.py's functions compile, never cl.exe by hand.
- Background jobs die some minutes after your reply ends, so the loop only runs while your turn lasts.

## 4. Shared tools
Guarded: tools/, Source/Include (not the generated D2R/Structs.h), Source/Proto, build/config.json, build/toolchain.sha256,
build/library_functions.json. Review every change before the loop uses it. A change to how matches are judged also needs a decision that names
the commit. The user left those decisions to the coordinator (their words, 05:10 UTC Dec 23: "On questions you have for me I want you to use best
judgement"). The verifier doesn't accept such a change by itself.

**In use at the stop** (reviewed_guard.txt = 7074d7ea44, plus the batches' own commits):
| Tool | Last accepted change |
| --- | --- |
| match.py | c0310c8bf5: one variable of the unit, one address |
| ltcg.py | 16533f48a8: `movabs` counts as an argument setup |
| stackargs.py | c39fd73184: room for wider frames (same patch as 0c6215a7a2) |
| consistency.py | 783d5d96b4: a real type outranks `char[]` and `void*` |
| homeslot.py | c388ef4b6e: whole slots |
| pgo.py, tlssched.py, headers.py, submit.py, verify.py | as at c0310c8bf5, headers.py e922baf9d1 |

**Accepted by the coordinator at 08:58 UTC Dec 23, not in use yet:**
- 45897f8294, 9d6ca7f853, 2c29e7c808 (name check in consistency.py). On main already. I read and tested them up to 4adafedbaa.
- 2552f8b42e (loop padding, ltcg.py), 0b6fbe3ef1 (dropped arguments, then the guard layouts, match.py), 85b1901f49 (home slots of pushed
  registers, homeslot.py). Lane 15 merges them. Compare each merged commit with the reviewed one first:
  `diff <(git diff C~1 C | grep '^[-+]') <(git diff M~1 M | grep '^[-+]')`, and run tools/ltcg_layouttest.py, pgo_droppedtest.py, homeslot_pushedtest.py,
  homeslot_slottest.py, stackargs_test.py. I cherry-picked all three on 4adafedbaa: they apply, and all five tests pass together.

What I tested, so nobody does it twice:
- 2552f8b42e: random padding forced at every loop head it may pad (tests/fuzz.py), 1,144 padded layouts, no instruction changed, no branch to another
  place. 900 recorded callers still equal. Its two real cases compared instruction by instruction (tests/seq.py).
- 0b6fbe3ef1: 33 kinds of wrong guard on two functions refused (tests/guard.py), 122 sources with one changed value refused (tests/lit.py),
  400 recorded functions with a guard give the same result with old and new code.
- 85b1901f49: about 1,090 random changes to the original's code and unwind records of 0x1407E32A0, none accepted (tests/imgmut.py). All 471 recorded
  functions with moved home slots unchanged (tests/hs.py). Chained unwind records: read in the code, no real function with one was tested.
- The name-check changes: of 118 waiting sources 12 now refused and 3 now accepted. They never touch the comparison of bytes (tests/cons2.py).

New tools on main that judging doesn't use: board, claim, workqueue, datadefs, equiv, linkstat, onetype, signatures, start_values.

## 5. Standards
A match counts when the plain unit build equals the image byte for byte, after the accepted passes only, and the source agrees with the verified tree.

**Held or sent back, in the target and in its own helpers:**
- `_ReadWriteBarrier()` and hand-written volatile reads or writes: back, except the one read in SkillLevel.h (section 7). The author can resubmit once it's equal without them.
- A volatile write that never runs: back, also in a copied-in callee.
- `x = x;`: back.
- `__restrict` without evidence: held. 0x14061D580 was a one-off, because it only repeats a recorded declaration.
- Uninitialised, unused or unreachable code (the /W4 warnings in verify_safe_hold.py): back.
- Library, protected and missing code: held, never a target. PopcornFX, FreeType, EnTT, RapidJSON, jsoncpp, libtommath and stb_image are targets.

**Allowed:**
- A labelled `_ReadWriteBarrier()` or self-store in a copied-in callee, if that callee is equal at its own address and the original really reads the
  memory again. Look at that second read in the image yourself, and the source must give its address.
- A steering loop with nothing volatile in it, if it's labelled.
- A field declared volatile or `std::atomic`, if a locked write to the same field of the same type is proven. The target's own locked instruction
  proves it. Otherwise the source has to name the address.
- A field declared volatile where the image itself repeats the load with nothing between.
- 0 or nullptr for an argument in the reviewed table, with a line that the original value isn't known. Not for anything else.
- Moved home slots, one for one, labelled. The user said yes to these and later ones.
- A hand-written static guard where a real `static` isn't equal. Its destructor is only named by address, so it has to say so.
- No rule on block order: a difference there is a difference.

**Recorded with a known fault, they stay:** 0x140079D20, 0x14016A2B0, 0x140655FD0, 0x140656060 (one static at two addresses, so match.py calls them DIFF today),
0x140172B80 and 0x14036BAF0 (self-store), and about 1,370 with a barrier or a volatile access from before the ruling.

**Proven locked writes:** +0x50819C (0x140C38AA5, 0x140C37D25, 0x140C387FF). +0x08 of the shared text (0x14061D0F3, 0x14061D107). +0xC8 of the job
(0x14090DB3A, 0x14090DBB8). The last one covers 0x140906270 (recorded 00:04 UTC) and 0x1409061D0: 0x140919890 clears the same scene and, at 0x140919996,
hands its +0x20 to 0x14090D6F0, the release that 0x14090DB20 uses on its job. So it's the same type.

## 6. Unused arguments (build/ltcg_dropped_args.json)
The table isn't guarded. Read each commit to it. The user gave a standing yes: the verifier checks, lane 17 or its successor adds.
approved_args.json has what I passed (425 callees, 473 arguments), counted from 0 (`argument` in results is one more).
1. `argsum.sh 0xVA:index` does the register checks. For stack arguments: `stackback.py`, `slotflow.py`.
2. No call or tail call may set the argument. A leftover from other code is fine: look at each one.
3. The body must not read it on any path, nor pass it on. Its home slot must be overwritten before it's read.
4. The callee's recorded definition must declare it (`this` is 0). Without a definition it can pass, and the definition must declare it later.
5. `python3 -I approve.py 0xVA:index` notes the pass. A table entry without one holds its matches.

- **Passed, not in the table yet:** 0x140905E20 argument 0 and 0x140C2B320 argument 0 (lane 10's). Lane 17 adds them.
- **Failed, in the table all the same:** 0x14039C240 argument 0 and 0x14041EFA0 argument 4. Matches on them are held (0x14041CF60).
- **Failed:** 0x14101A300 a4, 0x14032CE10 a6, 0x14016F3F0 a0, 0x1405C0740 a0, 0x1406D3570 a3, 0x14044CA20 a7, and those in refused_args.json.
- **Exceptions that stay:** 0x140365260 index 4, 0x140A6C870 index 1.
- **Without a recorded definition:** 141 callees, in nodef.json. When one is submitted, check that it declares the argument.

## 7. What is held now, and why
- **SkillLevel.h is allowed, not held.** Source/Include/D2R/SkillLevel.h has one volatile read for the skill level cap. The coordinator told the user what was on
  hold (cmsg_017QJYijD6GxpPLChZtKYwzDH1cjpjUu5aNiU3UbQRXpN3) and the user answered "Yeah go for it" (08:59:10 UTC Dec 23,
  cmsg_017QJYijD6GxpPLChZtKYwzDCAa5P75MH3MciD83Z6Ei2e). This covers that read as the header stands now, blob b56f48775236, and nothing else: no other volatile read, and
  no wider one if the header changes. verify_safe_hold.py compares the blob, and holds the header's users again if it changes.
  - It's 13 submissions, all from chat 2r-c104. The 26 in my report counted two files each: 0x1400D9480, 0x1400EF9D0, 0x1402C0E60, 0x1402C1170, 0x1403AE650, 0x1403AEA20,
    0x1403B2C20, 0x140448AE0, 0x140448DD0, 0x14048A0C0, 0x14048A1B0, 0x14048AD80, 0x1404BFA00. Judge them like any other.
  - Committed in 0cde822acb and cd2319829d (07:50 and 07:51 UTC Dec 23, chat 2r-c104). The claim also stands in AGENTS.md, docs/MATCHING_LESSONS.md, docs/notes/claude.md.
  - The image: all 13 read the limit twice, in the compare and again after its conditional jump, with only that jump between. Of 134 places in the game code
    that compare with this limit, 104 have that shape (tests/cap.py).
- **`__restrict`:** 0x140B56DE0, 0x1414E9B70. Also 0x14026CD40 and 0x1400E8E20 if they come back.
- **0x141287E90:** never, as long as it has the barrier (hold_vas.json).
- **0x1410FA190, 0x1410EF090, 0x1410F8230:** only after 0x140C0FD50 is recorded (after_vas.json).
- **0x1413ABEE0** goes back in the next batch (barrier in the target). 0x140FB9E20 is cleared.
- **0x14117F6F0** needs a matcher change that nobody has built.
- Never targets: 0x140022A50 to 0x1400241DC and the 106 open functions below (libvpx assembly).

## 8. Next, in this order
1. Compare lane 15's merges with the reviewed commits, accept, restart, and work through the queue.
2. Review 1def2f560c (branch lane16-missing-functions). I only read its message and file list: build/functions.json, build/config.json and names.csv, 189 functions
   added, 0x1400712F1 and 0x1400ED7B7 dropped. Still to test: starts and ends against the image, overlaps, no library or protected code among them, and that
   no recorded or submitted function is one of the two dropped.
3. Judge seven records again that a late submit replaced: 0x14006BA70, 0x140111770, 0x140188B50, 0x140188D20, 0x140188EF0, 0x1400ADE30, 0x1400AE000
   (d2r/lane16/repo-sweep.md). They should get the stamp the normal way. If one doesn't pass, leave its record and tell the coordinator.
4. Lane 13's patch for eight protobuf functions (tools/pgo.py) comes later.

## 9. Things that cost me time
- Two loops ran side by side for a minute once. restart.sh refuses now, but check `pgrep -f verify_loop.sh` yourself.
- After a container restart: `uptime`, then restart.sh. An unpushed batch isn't lost, its submissions are still in the queue.
- Other chats push tool changes at any time, so the loop stops often. Read the diff first. Most don't touch judging.
- INCONSISTENT on a recorded source means that a name or a type in the tree changed since. The bytes are still equal.
- grep the source and what it includes: a volatile can sit in a shared header, where the source doesn't show it.
- A checker change is best tested by what it could wrongly accept: change the source, change the image's bytes, force the pass where it doesn't belong.
