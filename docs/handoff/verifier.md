# Verifier handoff to chat 2r-c104, Dec 23 2026, about 10:00 UTC

The user confirmed at 09:44:58 UTC that 2r-c104 is the verifier. The other verify loop (three chats in a row, all called "claude") is stopped for good and records nothing more.
Nothing is half recorded. This file says what that loop checked, what is held and why, and what is open. Everything was true when written: check it again before you rely on it.
Scripts, tests and state files are in docs/handoff/verifier/. **Requests from other chats to the verifier are in docs/handoff/verifier-requests.md.**

## 1. Where things stand
- Last batch of the stopped loop: 596ac25c0c (09:44 UTC). Its log holds every batch from 09:18 on, except 2286795fc5 and the reopening 6990873224.
- Nine matching chats submit to the same queue: lanes 19 to 27. They follow docs/MATCHING_LESSONS.md and their own brief, which has the rules in section 5. Their claim ids start with 2r-l19 to 2r-l27.
- The coordinator is the chat that runs those lanes for the user. Lane 24 changes the shared matcher and claim tools, and lane 26 edits build/ltcg_dropped_args.json. Both wait for the verifier's pass.
- Waiting when this was written: the four font functions in section 7, and whatever came in after 09:44.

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
  runs verify_safe_hold.py on up to 200 submissions, lowest address first, 4 jobs, and that pushes the batch. It sleeps 60 s when idle.
- verify_safe_hold.py compiles each source once, decides hold or send back by the rules in section 5, and hands the rest to tools/verify.py.
  Why something is held: /home/claude/held_now.json.
- `scripts/back.py VA "note"` sends one back, `scripts/clear.py VA` clears a held one, `scripts/try.py VA FILE` compiles a source and records nothing,
  `scripts/refs.py VA` lists every reference to an address, `scripts/watch.sh SECONDS` returns when something needs you.
- foreign.py stops the loop when another chat records (its base line is in /home/claude/foreign_base: commit and number of log lines).
- By hand: to send one back, back_vas.json, {"VA": [sha256 of candidate.cpp, note for the author]}. To clear a held one: steer_ok.json, {"VA": sha256}.
  A new source for the same address is judged afresh.
- TMPDIR must be unset (`env -u TMPDIR`). Use `python3 -I`. Only match.py's functions compile, never cl.exe by hand.
- Background jobs die some minutes after your reply ends, so the loop only runs while your turn lasts.

## 4. Shared tools
Guarded: tools/, Source/Include (not the generated D2R/Structs.h), Source/Proto, build/config.json, build/toolchain.sha256, build/library_functions.json.
Review every change before you use it. In the lanes' arrangement the coordinator decides on a change to how matches are judged, after the verifier's review.

**In use when the loop stopped:** c7adaba471 (reviewed_guard.txt).
| Tool | Last accepted change |
| --- | --- |
| match.py | cbc651ea2e: the static-guard pass also runs after unused arguments are taken out |
| ltcg.py | 4a2f48c621: branch lengths settle before a loop head's padding |
| homeslot.py | 675f4340ec: a pushed register in a home slot is a local |
| consistency.py | 2c29e7c808, 9d6ca7f853, 45897f8294 |
| stackargs.py, pgo.py, tlssched.py, headers.py, submit.py | as in the table of a18c5c2038 |
| verify.py | 426daf810d: `--hold` |
| build/functions.json, build/config.json | c7adaba471: 189 functions added, two double counts dropped |
| Source/Include/D2R/BlzString.h | 38d693f18a: names and addresses. About 1,000 of its 4,015 recorded users compiled again, all equal |
| ltcg_tailtest's source | fc4f7777f2 |

Reviewed this morning:
- The three merges 4a2f48c621, cbc651ea2e and 675f4340ec are line for line the reviewed commits 2552f8b42e, 0b6fbe3ef1 and 85b1901f49. All five test files pass on main.
- c7adaba471: I traced all 189 functions in the image with separate code (scripts/newfn.py, newfn2.py). Every end agrees, nothing overlaps.
- The seven records that a late submit had replaced (0x14006BA70, 0x140111770, 0x140188B50, 0x140188D20, 0x140188EF0, 0x1400ADE30, 0x1400AE000) are judged again and carry the stamp.
- **d1b6ec213f (branch lane24-stackargs-names): pass, not merged, it waits for the user.** Test source only: stackargs_test fails on main in case 9 and passes with it.
- **88285ec116 (branch lane24-tls-exe, `// iblis: tls:exe` = /GA for one unit): pass, not merged when this was written.**
  71,562 sources in the queue and the tests get the same switches as before. tls_test passes, and the consistency check compiles with the line's switch. I changed 40 random
  bytes of 0x140132DA0 in the image, and every one was refused. With the line added, 1,341 of 1,357 recorded functions with a guard give the same bytes and 16 don't. Lane 14's 12
  and lane 24's 16 are both right: 12 stop matching (0x14053B590, 0x140552310, 0x1405527D0, 0x140552BD0, 0x14058C790, 0x14058EA00, 0x140591AE0, 0x140591D10, 0x1406707C0,
  0x14086E560, 0x14086FB00, 0x140870000), and four are DIFF without the line too (one static at two addresses, section 5). None of the 1,357 has the line, so none changes.
  It frees 0x140132DA0, 0x1400E3490 and 0x140B30E20, all equal with it. One gap: only the author's logged run checks that the line is needed. verify.py doesn't.

## 5. Standards
A match counts when the plain unit build equals the image byte for byte, after the accepted passes only, and the source agrees with the verified tree.

**Held or sent back, in the target and in its own helpers:**
- `_ReadWriteBarrier()` and hand-written volatile reads or writes: back, except the one read in SkillLevel.h (section 7). The author can resubmit once it's equal without them.
- A volatile write that never runs: back, also in a copied-in callee.
- `x = x;`: back.
- `__restrict` without evidence that the original had it: not recorded. A proof from all call sites isn't enough: the coordinator allowed that at 09:23 UTC and
  withdrew it at 09:43, after 6990873224. A copied-in callee that has it counts too. 0x14061D580 was a one-off, because it only repeats a recorded declaration.
- A volatile member or cast that only settles the order of stores: back (0x1405AD0C0, 0x1410F1760). My loop missed that form until 09:43. verify_safe_hold.py now
  stops at every volatile that no `_Interlocked*` in the unit works on, reference counts aside.
- Uninitialised, unused or unreachable code (the /W4 warnings in verify_safe_hold.py): back.
- Library, protected and missing code: held, never a target. PopcornFX, FreeType, EnTT, RapidJSON, jsoncpp, libtommath and stb_image are targets.

**Allowed:**
- A labelled `_ReadWriteBarrier()` or self-store in a copied-in callee, if that callee is equal at its own address and the original really reads the
  memory again. Look at that second read in the image yourself, and the source must give its address.
- A steering loop with nothing volatile in it, if it's labelled. Confirmed on 2026-12-23 (the owner left it to 2r-c104): only after ordinary code was tried, one or two in a function.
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
+0x2A of the thread pool's job (0x1407C173E, xchg in 0x1407C1620). It covers 0x140D44A00, whose source has to name the address.

## 6. Unused arguments (build/ltcg_dropped_args.json)
The table isn't guarded. Read each commit to it. The user gave a standing yes: the verifier checks, lane 17 or its successor adds.
approved_args.json has what I passed (430 callees, 479 arguments), counted from 0 (`argument` in results is one more).
1. `argsum.sh 0xVA:index` does the register checks. For stack arguments: `stackback.py`, `slotflow.py`.
2. No call or tail call may set the argument. A leftover from other code is fine: look at each one.
3. The body must not read it on any path, nor pass it on. Its home slot must be overwritten before it's read.
4. The callee's recorded definition must declare it (`this` is 0). Without a definition it can pass, and the definition must declare it later.
5. `python3 -I approve.py 0xVA:index` notes the pass. A table entry without one holds its matches.

- **Passed today and in the table:** 0x140F02E80 argument 2, 0x140806D20 arguments 4 and 5, 0x1400ACF00 argument 0, 0x140905E20 argument 0, 0x140C2B320 argument 0.
- **Passed, for lane 26 to add:** 0x14044E510 argument 3 (three call sites: 0x1403A9D87, 0x14044ED40, 0x14045CFA8).
- **Passed after another chat used it:** 0x140CAF2E0 argument 0 (one call site, 0x140CAEC12). Not in the reviewed table when this was written.
- **Failed, in the table all the same:** 0x14039C240 argument 0 and 0x14041EFA0 argument 4. Matches on them are held (0x14041CF60).
- **Failed:** 0x14101A300 a4, 0x14032CE10 a6, 0x14016F3F0 a0, 0x1405C0740 a0, 0x1406D3570 a3, 0x14044CA20 a7, and those in refused_args.json.
- **Exceptions that stay:** 0x140365260 index 4, 0x140A6C870 index 1.
- **Without a recorded definition:** 141 callees, in nodef.json. When one is submitted, check that it declares the argument.

## 7. What is held now, and why
- **Four font functions wait in the queue and should go back to chat 2r-l21a:** 0x1409F7CF0, 0x140A0FD40, 0x1409F84C0, 0x1409F8310. Each carries a copied-in helper with
  `__restrict`. The bytes are equal. Lane 21 knows and won't send them in that form again. The stopped loop didn't send them back.
- **Not restored:** the eight functions that 6990873224 reopened.
- **SkillLevel.h is allowed** as the header stands, blob b56f48775236: its one volatile read and no other. The user said so (08:59:10 UTC Dec 23).
- **0x141287E90:** never, as long as it has the barrier. **0x1410FA190, 0x1410EF090, 0x1410F8230:** only after 0x140C0FD50 is recorded.
- **0x14117F6F0** needs a matcher change that nobody has built. **0x14026CD40, 0x1400E8E20:** `__restrict`.
- **Sent back today, with a note each:** 0x14010FD50, 0x14045AF00 (the label beside the barrier has to name the second read: 0x14010FDF1, 0x14045AFDB), 0x14045B2A0 (equal
  without its barrier), 0x14039E800 (two volatile reads of its own), 0x140B33F10, 0x14132A1B0, 0x140D44A00.
- **Library code, sent back:** 0x140E2D270, 0x1411339F0, 0x14116A1E0, 0x141466E80, 0x14149ABD0, 0x14153D030. Lane 25 checked the marks, and all six are right.
- **Recorded with a volatile read written by hand:** 0x1410BE640, 0x1410BE7B0, 0x1410C0AA0 (`IsUnique()`, all in 2286795fc5). Not judged by the stopped loop. Yours to decide.
- Never targets: 0x140022A50 to 0x1400241DC and the 106 open functions below (libvpx assembly).

## 8. Open for the verifier
The list is in docs/handoff/verifier-requests.md, so that every chat can add to it. Coming later: lane 13's patch for eight protobuf functions (tools/pgo.py).

## 9. Things that cost me time
- Two loops ran side by side for a minute once. restart.sh refuses now, but check `pgrep -f verify_loop.sh` yourself.
- After a container restart: `uptime`, then restart.sh. An unpushed batch isn't lost, its submissions are still in the queue.
- Other chats push tool changes at any time, so the loop stops often. Read the diff first. Most don't touch judging.
- INCONSISTENT on a recorded source means that a name or a type in the tree changed since. The bytes are still equal.
- grep the source and what it includes: a volatile can sit in a shared header, where the source doesn't show it.
- A checker change is best tested by what it could wrongly accept: change the source, change the image's bytes, force the pass where it doesn't belong.
- A clean-up of a shared header can stop recorded units from compiling when they define the same type themselves. Compile its users again before you accept it
  (the two that 38d693f18a broke were fixed by their own chat within half a minute).
