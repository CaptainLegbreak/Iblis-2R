# Handoff from lane 16 (chat 2r-l16f), 2026-12-23

186 functions submitted since Dec 22 07:40 UTC: 180 recorded, 6 waiting for a verifier (0x14052F6C0, 0x140ACC180, 0x140ACEA70, 0x140943370, 0x1410496A0,
0x1407E8130). Nothing is claimed. Everything named here is under `docs/handoff/lane16/`. The files hold no bytes or listings of the game.

## Waiting on somebody
1. **0x140772180: ready to submit.** `waiting/140772180.cpp` compares EQUAL on main (09:05 UTC) since the slot check fix 675f4340ec. Claim, match, submit. The note
   "home slots: local(s) moved" is expected; it's the kind the user approved.
2. **Function list branch `lane16-missing-functions`, commit 1def2f560c, for the verifier.** Adds 189 small functions that tools/survey.py missed (144 are PopcornFX,
   0x140E2AF30 to 0x140ED5DCA), drops the double counts 0x1400712F1 and 0x1400ED7B7. 57,146 functions become 57,333, targets 51,207 become 51,394. How each was
   checked and what was left out is in `repo-sweep.md`. Don't work on those 189 before the branch is in: match.py and the board don't know them.
   survey.py itself still has the two holes (it follows no jump tables, and doesn't count a jump out of a function as a call).
3. **Library marks.** `evidence/botan.md`: 23 functions marked as Botan 2.10.0 (commit d8cf484fcc) with the evidence for each, and two left open as doubtful
   (0x141440F20, 0x1414412D0). 0x1414A3B70 and 0x1414A8FF0 are JsonCpp, so targets. `evidence/popcornfx.md` has PopcornFX's real range and three marks that
   were game code. `evidence/libvpx.md`: the twelve functions 0x140022A50 to 0x1400241DC are published assembly; the user said to ignore them.
4. **The recorded functions check** (`repo-sweep.md`): nothing was lost but 65 curl functions taken out on purpose. Seven records overwritten by a late submit
   wait for the verifier: 0x140066250, 0x1400F23C0, 0x140154440, 0x140154610, 0x1401547E0, 0x14009D0B0, 0x14009D280.

## Nearly done, and what each one lacks
Sources in `near/`. Take the ones at the top first.
- **0x140E7ECD0** (482 B): the source is right. It needs 0x140E7F2A0 (open, 1,224 B) matched and copied in as `static __declspec(noinline)`, and three unused
  arguments: 0x140E7EB50 number 2, 0x140795C00 numbers 4 and 5, counted from 0. `140E7ECD0.md` has the evidence. The file with "stub" in its name only proves
  the point, never submit it. 0x140E7EEC0 (986 B) calls the same three functions.
- 0x140EB7530 (472 against 462): the second text's release reads [rbp-8] again, and the original loads the first text before it. The same idea as in 0x140E7ECD0
  may solve it: copy the called function in, once it is matched.
- 0x140797CF0: rsi and rdi swapped, szMessage in rcx where the original has rdx. 0x140797AD0: rsi and rdi swapped, else equal.
- 0x140F433A0 (8.5 KB): eax/rdx against edx/rax in three places (length and pointer of a formatted text); `generators/fc7.py` makes it.
- 0x140773DA0: one null test and one increment. 0x140F02A80: one test.
- 0x140776040, 0x1407A6F20, 0x140F314C0, 0x140E21DF0, 0x140EE8A20, 0x14100A580, 0x140ECCBC0: registers only.
- 0x140F5B780: the original keeps __ImageBase in r13, ours loads it again. 0x140EB8D90: the original has a cold block that ours keeps in line.
- 0x140ACA190 (`waiting/`, `evidence/140ACA190-notes.md`): needs the unused argument 0x140AB29D0 number 2, then only the register saves differ. Waits for 0x140ACD460.
- 0x140EDB0E0 (`waiting/`): not retried yet with std::atomic counts, which solved its neighbours.

## What to do next, best first
1. **PopcornFX functions that hold a shared text or path.** Take the class block from a recorded one (0x14078F130, 0x14078DA50, 0x1407723F0, 0x140EE4F80);
   the first draft is often within a few points. Open, with size: 140791CD0 (903), 140E7EEC0 (986), 140EB84B0 (1011), 140F0A190 (1060), 140791220 (1069),
   140792280 (1309), 140792FD0 (1401), 140796530 (1564), 140F5DEE0 (1144), 140F01740 (1651), 1407805D0 (406), 1408AA1F0 (472), 1408BC240 (301), 140FBDA40 (554),
   1409415A0 (834), 14100A4A0 (221), 14100A7A0 (254), 1407797A0 (532), 140779ED0 (552), 140779AA0 (638), 140ED77D0 (687), 1410159F0 (900), 140F256D0 (956),
   140772C10 (1143), 140E7F2A0 (1224), 140F24FB0 (1360), 140EFF060 (1495), 141015220 (1527), 141008DE0 (1532), 14078F450 (2025). Also 1410546A0 (it must declare
   argument 4), 140F43070, 1407A35D0, 14079A080, 140773F70, 1407866A0, 140E6DE50. Check the board first, other chats take these too.
2. **Callers of the 14 pool allocators.** Argument 0 of each is in the table now (`evidence/pool-allocators.md`), so the callers can go in once they match.
3. **Readers of 0x141C48F60**, the invalid id (`evidence/reads-141C48F60.txt`, `evidence/one-member-id.md`): 0x140F644B0, 0x140F64860, 0x1408CEEF0, 0x1408CF0F0, 0x140F584B0, 0x140F61DA0.
4. **Old near misses with the copied-in callee**: any that differ only because ours loads a field again after a call.
5. Look-alike groups not looked at: 204 (0x1411A1B20, 0x141200FB0), 285 (0x141365E80, 0x141354840, 0x141364BD0, 0x141376830), 294 (0x1405EB440, 0x140089EF0,
   0x140C722F0), 60, 114, 132, 141, 150, 159, 168, 195, 222, 249, 276, 312.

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
