# Verifier handoff to chat 2r-c104, Dec 23 2026, about 10:00 UTC

**2026-12-30, 21:45 UTC: chat 2r-vf30 took over the review, on the owner's word of today ("Do it", to the question whether to start a review chat).** 2r-c104 has recorded nothing since 2026-12-27 15:14 UTC. If 2r-c104 is
back: please write a line under "Open" in verifier-requests.md before you record, and we split the queue there (proposal: you take addresses from 0x140A00000 up, I take those below). The standards of section 5 stand as they are.
The addresses in the older parts of this page are build 95032's. How 2r-vf30 works: scripts/review.py compiles every submission and marks what needs a look, scripts/record.py records or sends back through tools/verify.py.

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
- The seven records that a late submit had replaced (0x140066250, 0x1400F23C0, 0x140154440, 0x140154610, 0x1401547E0, 0x14009D0B0, 0x14009D280) are judged again and carry the stamp.
- **d1b6ec213f (branch lane24-stackargs-names): pass, not merged, it waits for the user.** Test source only: stackargs_test fails on main in case 9 and passes with it.
- **88285ec116 (branch lane24-tls-exe, `// iblis: tls:exe` = /GA for one unit): pass, not merged when this was written.**
  71,562 sources in the queue and the tests get the same switches as before. tls_test passes, and the consistency check compiles with the line's switch. I changed 40 random
  bytes of 0x140111680 in the image, and every one was refused. With the line added, 1,341 of 1,357 recorded functions with a guard give the same bytes and 16 don't. Lane 14's 12
  and lane 24's 16 are both right: 12 stop matching (0x1404CCCF0, 0x1404E3A60, 0x1404E3F20, 0x1404E4320, 0x14051DDC0, 0x140520030, 0x140523150, 0x140523380, 0x140600F10,
  0x14086E560, 0x14086FB00, 0x1407FEDC0), and four are DIFF without the line too (one static at two addresses, section 5). None of the 1,357 has the line, so none changes.
  It frees 0x140111680, 0x1400CBE80 and 0x140AB6E60, all equal with it. One gap: only the author's logged run checks that the line is needed. verify.py doesn't.

## 5. Standards
A match counts when the plain unit build equals the image byte for byte, after the accepted passes only, and the source agrees with the verified tree.

**Held or sent back, in the target and in its own helpers:**
- `_ReadWriteBarrier()` and hand-written volatile reads or writes: back, except the one read in SkillLevel.h (section 7) and a write that nothing reads (below). The author can resubmit once it's equal without them.
- A volatile write that never runs: back, also in a copied-in callee.
- `x = x;`: back.
- `__restrict` without a written proof beside it: back. See the owner's ruling of 2026-12-30 under **Allowed**. A copied-in callee that has it needs the proof too.
- A volatile member or cast that only settles the order of stores: back (0x14053E790, 0x14106D480). My loop missed that form until 09:43. verify_safe_hold.py now
  stops at every volatile that no `_Interlocked*` in the unit works on, reference counts aside.
- Uninitialised, unused or unreachable code (the /W4 warnings in verify_safe_hold.py): back.
- Library, protected and missing code: held, never a target. PopcornFX, FreeType, EnTT, RapidJSON, jsoncpp, libtommath and stb_image are targets.

**Allowed:**
- **`__restrict` with proof (the owner, 2026-12-30: "Allow with proof").** It replaces the refusal of 2026-12-23, and it covers `__restrict` only: barriers, volatile, made-up
  arguments and everything else in this section stand as they are. The proof is a comment beside the keyword that shows why nothing else the function reads or writes can overlap
  what the pointer reaches. It names every call site by address and what each one passes (a local of the caller, a fresh allocation, separate objects), and says that the function's
  address is never taken, or who calls it through a pointer. Check the addresses in the image. Equal bytes are not a proof, and "the link knew" without the call sites isn't one either.
- **A volatile write that nothing reads (the owner, 2026-12-31: "Do both", on the proposal "only where the game writes a value that nothing ever reads, with that write named in the source").**
  A local may be declared volatile only when the image keeps a write to it that nothing ever reads. The comment beside it gives the address of that write, and of the write over it or the
  end of the function that shows no read comes between. Check both in the image, and that the plain form isn't equal. It covers that write only: a volatile read, a volatile global or field,
  and every other use stay refused as before.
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

**Recorded with a known fault, they stay:** 0x14006EFD0, 0x14013BFC0, 0x1405E66A0, 0x1405E6730 (one static at two addresses, so match.py calls them DIFF today),
0x140143DA0 and 0x140320700 (self-store), and about 1,370 with a barrier or a volatile access from before the ruling.

**Proven locked writes:** (build 91923, 2r-vf30) +0xC8 of the resource (0x1407CE7A7, with +0xC4 at 0x1407CE796). +0x74 of the evaluator's page (0x140EC9057). +0x179 of the log sink (0x1412A2C65), the global 0x141DCE268 (0x141287C97). +0x04 of the graphics resource (0x1407DB7DE). The rest are 95032's: +0x50819C (0x140C38AA5, 0x140C37D25, 0x140C387FF). +0x08 of the shared text (0x14061D0F3, 0x14061D107). +0xC8 of the job
(0x14090DB3A, 0x14090DBB8). The last one covers 0x140894C60 (recorded 00:04 UTC) and 0x140894BC0: 0x1408A8280 clears the same scene and, at 0x140919996,
hands its +0x20 to 0x14089C0D0, the release that 0x14089C500 uses on its job. So it's the same type.
+0x2A of the thread pool's job (0x1407C173E, xchg in 0x140750DD0). It covers 0x140CC15A0, whose source has to name the address.

## 6. Unused arguments (build/ltcg_dropped_args.json)
The table isn't guarded. Read each commit to it. The user gave a standing yes: the verifier checks, lane 17 or its successor adds.
approved_args.json has what I passed (430 callees, 479 arguments), counted from 0 (`argument` in results is one more).
1. `argsum.sh 0xVA:index` does the register checks. For stack arguments: `stackback.py`, `slotflow.py`.
2. No call or tail call may set the argument. A leftover from other code is fine: look at each one.
3. The body must not read it on any path, nor pass it on. Its home slot must be overwritten before it's read.
4. The callee's recorded definition must declare it (`this` is 0). Without a definition it can pass, and the definition must declare it later.
5. `python3 -I approve.py 0xVA:index` notes the pass. A table entry without one holds its matches.

- **Passed today and in the table:** 0x140E7EB50 argument 2, 0x140795C00 arguments 4 and 5, 0x14009C180 argument 0, 0x140894810 argument 0, 0x140BB0430 argument 0.
- **Passed, for lane 26 to add:** 0x140402F00 argument 3 (three call sites: 0x1403A9D87, 0x14044ED40, 0x14045CFA8).
- **Passed after another chat used it:** 0x140C32DE0 argument 0 (one call site, 0x140CAEC12). Not in the reviewed table when this was written.
- **Failed, in the table all the same:** 0x1403C69D0 argument 4. Matches on it are held (0x1403C4970). 0x140350D20 argument 0 stood here too; 2r-vf30 passed it on 2026-12-31 (the slot read at +3A8 is a local's).
- **Failed:** 0x140F96030 a4, 0x1402E3B40 a6, 0x140140CC0 a0, 0x140551CD0 a0, 0x1406637F0 a3, 0x140401410 a7, and those in refused_args.json.
- **Exceptions that stay:** 0x140319DF0 index 4, 0x1409F2B60 index 1.
- **Without a recorded definition:** 141 callees, in nodef.json. When one is submitted, check that it declares the argument.

## 7. What is held now, and why
- **Four font functions wait in the queue and should go back to chat 2r-l21a:** 0x1409850E0, 0x14099D130, 0x1409858B0, 0x140985700. Each carries a copied-in helper with
  `__restrict`. The bytes are equal. Lane 21 knows and won't send them in that form again. The stopped loop didn't send them back. (Since 2026-12-30 they may come in with the proof written beside it.)
- **Not restored:** the eight functions that 6990873224 reopened.
- **SkillLevel.h is allowed** as the header stands, blob b56f48775236: its one volatile read and no other. The user said so (08:59:10 UTC Dec 23).
- **0x141203340:** never, as long as it has the barrier. **0x141075DF0, 0x14106ADB0, 0x141073E90:** only after 0x140B95090 is recorded.
- **0x1410FB1D0** needs a matcher change that nobody has built. **0x140225E40, 0x1400D1920:** `__restrict` (allowed with proof since 2026-12-30).
- **Sent back today, with a note each:** 0x1400F09A0, 0x14040F700 (the label beside the barrier has to name the second read: 0x14010FDF1, 0x14045AFDB), 0x14040FAC0 (equal
  without its barrier), 0x1403532C0 (two volatile reads of its own), 0x140AB9F50, 0x1412A3C00, 0x140CC15A0.
- **Library code, sent back:** 0x140DA8FA0, 0x1410AF3B0, 0x1410E5D30, 0x1413D8840, 0x14140C5A0, 0x1414AE9F0. Lane 25 checked the marks, and all six are right.
- **Recorded with a volatile read written by hand:** 0x14103A370, 0x14103A4E0, 0x14103C7D0 (`IsUnique()`, all in 2286795fc5). Not judged by the stopped loop. Yours to decide.
- Never targets: 0x140022A50 to 0x1400241DC and the 106 open functions below (libvpx assembly).

## 8. Open for the verifier
**Structs.h and build/members.json are those of Dec 27 (2r-vf30, 2026-12-31).** I recorded with --skip-headers. tools/headers.py refuses the header made from today's tree: 20 or so errors at eight places, from local or nested types that new
sources use as members (Item_140866560, ClipRef_140171A60, FT_DriverRec_ and five more). The old header stays. The generator has to learn those forms, which is a tool change. scripts/warmcache.py fills the cache in about 28 minutes.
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
