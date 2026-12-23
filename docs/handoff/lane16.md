# Handoff from lane 16 (chat 2r-l16f), 2026-12-23

186 functions submitted since Dec 22 07:40 UTC: 180 recorded, 6 waiting for a verifier (0x14059DFF0, 0x140B46140, 0x140B489D0, 0x1409B5FC0, 0x1410CD970,
0x1408592E0). Nothing is claimed. Everything named here is under `docs/handoff/lane16/`. The files hold no bytes or listings of the game.

## Waiting on somebody
1. **0x1407E32A0: ready to submit.** `waiting/1407E32A0.cpp` compares EQUAL on main (09:05 UTC) since the slot check fix 675f4340ec. Claim, match, submit. The note
   "home slots: local(s) moved" is expected; it's the kind the user approved.
2. **Function list branch `lane16-missing-functions`, commit 1def2f560c, for the verifier.** Adds 189 small functions that tools/survey.py missed (144 are PopcornFX,
   0x140EAF200 to 0x140ED5DCA), drops the double counts 0x1400712F1 and 0x1400ED7B7. 57,146 functions become 57,333, targets 51,207 become 51,394. How each was
   checked and what was left out is in `repo-sweep.md`. Don't work on those 189 before the branch is in: match.py and the board don't know them.
   survey.py itself still has the two holes (it follows no jump tables, and doesn't count a jump out of a function as a call).
3. **Library marks.** `evidence/botan.md`: 23 functions marked as Botan 2.10.0 (commit d8cf484fcc) with the evidence for each, and two left open as doubtful
   (0x1414CF550, 0x1414CF900). 0x1415321B0 and 0x141537630 are JsonCpp, so targets. `evidence/popcornfx.md` has PopcornFX's real range and three marks that
   were game code. `evidence/libvpx.md`: the twelve functions 0x140022A50 to 0x1400241DC are published assembly; the user said to ignore them.
4. **The recorded functions check** (`repo-sweep.md`): nothing was lost but 65 curl functions taken out on purpose. Seven records overwritten by a late submit
   wait for the verifier: 0x14006BA70, 0x140111770, 0x140188B50, 0x140188D20, 0x140188EF0, 0x1400ADE30, 0x1400AE000.

## Nearly done, and what each one lacks
Sources in `near/`. Take the ones at the top first.
- **0x140F03000** (482 B): the source is right. It needs 0x140F035D0 (open, 1,224 B) matched and copied in as `static __declspec(noinline)`, and three unused
  arguments: 0x140F02E80 number 2, 0x140806D20 numbers 4 and 5, counted from 0. `140F03000.md` has the evidence. The file with "stub" in its name only proves
  the point, never submit it. 0x140F031F0 (986 B) calls the same three functions.
- 0x140F3B860 (472 against 462): the second text's release reads [rbp-8] again, and the original loads the first text before it. The same idea as in 0x140F03000
  may solve it: copy the called function in, once it is matched.
- 0x140808E10: rsi and rdi swapped, szMessage in rcx where the original has rdx. 0x140808BF0: rsi and rdi swapped, else equal.
- 0x140FC7670 (8.5 KB): eax/rdx against edx/rax in three places (length and pointer of a formatted text); `generators/fc7.py` makes it.
- 0x1407E4EC0: one null test and one increment. 0x140F86DB0: one test.
- 0x1407E7160, 0x140818040, 0x140FB57F0, 0x140EA60C0, 0x140F6CD50, 0x14108E850, 0x140F50EF0: registers only.
- 0x140FDFA50: the original keeps __ImageBase in r13, ours loads it again. 0x140F3D0C0: the original has a cold block that ours keeps in line.
- 0x140B44150 (`waiting/`, `evidence/140B44150-notes.md`): needs the unused argument 0x140B2CA70 number 2, then only the register saves differ. Waits for 0x140B473C0.
- 0x140F5F410 (`waiting/`): not retried yet with std::atomic counts, which solved its neighbours.

## What to do next, best first
1. **PopcornFX functions that hold a shared text or path.** Take the class block from a recorded one (0x140800250, 0x1407FEB70, 0x1407E3510, 0x140F692B0);
   the first draft is often within a few points. Open, with size: 140802DF0 (903), 140F031F0 (986), 140F3C7E0 (1011), 140F8E4C0 (1060), 140802340 (1069),
   1408033A0 (1309), 1408040F0 (1401), 140807650 (1564), 140FE21B0 (1144), 140F85A70 (1651), 1407F16F0 (406), 14091B800 (472), 14092D880 (301), 141041D10 (554),
   1409B41F0 (834), 14108E770 (221), 14108EA70 (254), 1407EA8C0 (532), 1407EAFF0 (552), 1407EABC0 (638), 140F5BB00 (687), 141099CC0 (900), 140FA9A00 (956),
   1407E3D30 (1143), 140F035D0 (1224), 140FA92E0 (1360), 140F83390 (1495), 1410994F0 (1527), 14108D0B0 (1532), 140800570 (2025). Also 1410D8970 (it must declare
   argument 4), 140FC7340, 1408146F0, 14080B1A0, 1407E5090, 1407F77C0, 140EF2180. Check the board first, other chats take these too.
2. **Callers of the 14 pool allocators.** Argument 0 of each is in the table now (`evidence/pool-allocators.md`), so the callers can go in once they match.
3. **Readers of 0x141D38140**, the invalid id (`evidence/reads-141D38140.txt`, `evidence/one-member-id.md`): 0x140FE8780, 0x140FE8B30, 0x140940760, 0x140940960, 0x140FDC780, 0x140FE6070.
4. **Old near misses with the copied-in callee**: any that differ only because ours loads a field again after a call.
5. Look-alike groups not looked at: 204 (0x141226390, 0x141285B00), 285 (0x1413F4C60, 0x1413E31D0, 0x1413F3A10, 0x141405640), 294 (0x14065AD90, 0x14009A5F0,
   0x140CF2C50), 60, 114, 132, 141, 150, 159, 168, 195, 222, 249, 276, 312.

## Rules that were settled here
- No volatile read, barrier or `p = p;` in a target or in an own inline helper. A labelled barrier or self-store only in a copied-in callee that still equals its own
  address, where the original really reads the value again.
- std::atomic counts are fine where the original has the locked write to that field; the source says so.
- Sources that write `long volatile nRefs` only declare the count's type for the intrinsics; nothing reads it in a loop to steer the compiler.

## What worked, and the tools
- `levers.md`: every source form that made something equal, with the address. The ones that hold for everyone are in docs/MATCHING_LESSONS.md.
- `scripts/pv.py VA gen.py [CALLEE "[n]"]...`: scores a few hundred variants from a generator in seconds. The optional pairs try an unused argument without touching
  the table. `gen.py` has `gen()` that yields (label, source); `generators/` has about 150 of them; many build on an earlier one.
- `scripts/sd.py VA`: differences only, against the last scratch match. `scripts/evo.py VA SECONDS base.cpp`: random small edits, keep it under a minute.
  `scripts/ca.py VA...`: callers, and which stack arguments a function has. `scripts/score/`: the scorer they import.
- The scripts have this sandbox's paths in them (/root/scripts, /root/s/perm, /root/img-filled, /home/claude/iblis-2r). Copy them to those places or change the paths.
- `scripts/sweep/`: the check of the whole history and of the function list (`newfn.py`, `apply.py`, `fin2.py`).

## What didn't work
- `__declspec(noalias)` on a function that gets a local's address doesn't stop ours from reading the local again after the call; only the body in the same file does.
- fetch_sub, fetch_add and _InterlockedExchangeAdd don't leave the 8-byte temporary that the post-decrement of std::atomic leaves.
- Five look-alikes of 451 bytes were built differently in the original because they rarely ran; nothing in the source changes that.
