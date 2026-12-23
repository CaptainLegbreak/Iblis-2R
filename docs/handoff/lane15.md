# Handoff from lane 15 (chat 2r-n5kt), 2026-12-23

92 functions submitted, all plain unit builds. Nothing is claimed. This lane also owns the shared matcher and claim tools; lane 24 takes both over.
Sources that aren't in the queue are in `lane15/sources/<VA>.cpp`, scripts in `lane15/scripts/` (they find the repo by themselves).

## Checker changes: all accepted, all on main
| what | commit on main | reviewed as | tests |
|---|---|---|---|
| tools/ltcg.py: branch lengths settle before a loop head's padding | 4a2f48c621 | 2552f8b42e | ltcg_layouttest, ltcg_unwindtest, ltcg_tailtest |
| tools/match.py: the static-guard pass also runs after the unused arguments are out | cbc651ea2e | 0b6fbe3ef1 | pgo_droppedtest, pgo_guardtest |
| tools/homeslot.py: a pushed register kept in a home slot is a local | 675f4340ec | 85b1901f49 | homeslot_slottest, homeslot_pushedtest, homeslot_framelesstest |
| tools/stackargs.py: stack room also with longer instructions and rbp frames | c39fd73184 | 0c6215a7a2 | stackargs_test |

The first three were merged on Dec 23 as they were reviewed (same patches; their messages still say "branch only"). On main together with them pass: the tests above
plus oneaddress_test and submit_test. The one exception is ltcg_tailtest.py, which fails on main with and without them: a name check on the test's own source, since the tree now
types 0x1419E95F0 as `Binding[]`. The bytes are equal. The corrected test source is on branch `lane15-tailtest-names`; with it the test passes on main and
with the three changes. It touches tools/ltcg_tests/tail_14007A650.cpp only and waits for the verifier.

## Ready to submit: freed by those changes
Compared on main's tools on Dec 23: EQUAL, "unit". Claim, copy the source, run match.py again, submit.
- 0x14037E960, 0x14038EB80, 0x1403BE620, 0x1407E32A0: `lane15/sources/`.
- 0x140D166C0: queue/attempted/140D166C0/best.cpp.
- Lane 14's 38 table functions (see its handoff) were all EQUAL on the reviewed branch.
- Of the other loop padding cases 0x1404355E0 and 0x140604870 need other sources; the rule isn't what stops them.

## Near misses
- **0x140F3CBE0** (1248 of 1248 bytes, 3 differ): the flag "contents were swapped" sits in r12b, the original has r15b. About 120 hand-written forms and 280 rewrites tried.
  Not tried: the `Enter` helper of 0x140FA92E0, and the two forms that closed 0x140F83390 (below).
- **0x140F3D290** (1023 of 1023 bytes, 5 differ): in the last release of tNew the original has the pointer in rdx and the count in eax, ours rax and ecx. About 85 forms and
  280 rewrites tried. The 0x140F83390 forms weren't tried on the end of the function.
- **0x1405EBFE0**, and 0x1408374B0, 0x140837790, 0x140845E30, 0x140903D70, 0x140605BA0, which inline the same lookup 0x14058B720. Ruling: its recorded body may be copied
  in with its labelled barriers, but only exactly as recorded. With the exact body the clearing of the empty owner lands before the call, two instructions
  out of order. 0x1405AD0C0 never reads r9: if the verifier passes its argument 3 as unused, try these again first.
- **0x140936AA0** stays open and the checker stays as it is: a `movzx eax, byte ptr [rsp+0x40]` that only fed the removed stack argument 5 of 0x140942460 is left behind.
  Compiled without the argument, the call becomes a tail jump. The only one of 4,228 open sources with this fault.
- 0x140950560: notes and best source in the queue. 0x140D47CF0: try it again with the new ltcg.py, its jump length hung on the loop's padding.

## What to do next, best first
1. The five functions above.
2. **PopcornFX "Load" functions.** 0x140FA92E0 and 0x140F83390 are the templates (queue, submitted). Never started: 0x1410994F0 (1527 bytes; loads through 0x1410D9360, callbacks
   0x14109A160, resource parts from 0x141099CC0) and 0x14108D0B0 (1532 bytes; loads through 0x1410D8860, two calls of 0x140F3DD50, callbacks 0x14108DCF0, resource parts
   from 0x14108D880). Then their loader 0x140FA89C0 (2334 bytes), and 0x140F85A70 and 0x140F035D0 (untried), and the attempted 0x140FA9DC0, 0x14109A050, 0x1410D8970, 0x140FA9E90.
3. **Item functions around the flag at +0x147:** 0x1400BED40, 0x140272F20, 0x1403459D0, 0x1401F3EF0, 0x1402742C0, 0x14028AE10, 0x14031CF90, 0x140071440, 0x1400C0460, 0x14034ADA0,
   0x14034FE60, 0x1403557E0, 0x1400BDB40, 0x140314860, 0x140314F30. The forms are in MATCHING_LESSONS, "Item functions around the "has inventory" flag".
4. **Functions that add a component and fill it from JSON** (callers of 0x1406E5560): `gen_ad.py` and `gen_eb.py` write the units. Left: 0x14090EA80, 0x1408DE520, 0x140626ED0,
   0x14057ED20, 0x1408B0BE0.
5. **The look-alike list's share of this lane** (every ninth group from 5): open groups 5, 14, 32, 41, 50, 68, 86, 95, 104, 131, 149, 158, 176, 185, 230, 257, 293.
6. **The function list:** keep junk calls in protected code out of it (there, accept only targets aligned to 16 bytes), and check functions that jump past their recorded end;
   0x14105E100's size looks too small.
7. If lane 13's change to tools/pgo.py for the protobuf statics comes, it lands here for review and merging. Also open there: pgo.py pads every loop again when a static's
   initialiser moves; ltcg.py's `_lead` and `_pad_bytes` rule would tell which loops stay unpadded.

Four recorded functions were matched with two names for one address, which match.py now refuses: 0x140079D20, 0x14016A2B0, 0x140655FD0, 0x140656060. Corrected sources, EQUAL, are in
`lane15/sources/`. They stay recorded; swap the source if the coordinator asks.

## Rulings to keep
- `_ReadWriteBarrier()` only in a copied-in recorded callee, labelled; never in the target or a helper of one's own. No hand-written volatile reads, no `p = p;`.
- `std::atomic` only where a locked write to that field is proven, with the address beside it. `__declspec(noalias)` on a declaration is fine.
- No block-order pass: 18 functions differ only in block order, and matching them needs a source form. `iso.py` finds them. Only the owner can open this.
- Checker changes go on a branch, the verifier reviews, the coordinator names the commit, then it's merged alone.
- Not to be touched: libcurl, ICU, and everything open below 0x1400241DC (libvpx).

## Scripts
- `fv.py VA template`: compiles every mix of `<<<a|||b>>>` choices in one process, about ten a second, and ranks them by instructions. The main tool here.
- `dd.py`, `dg.sh`: our object against the image, instruction by instruction. `da.py`: the image alone. `od.py`: our object alone. `xd.py`: unwind information.
- `lt.py`: the same after the unused arguments are taken out. `put.sh VA:SRC`: puts a source in work/ and runs match.py.
- `idx.py` builds an index in the home folder; then `refs.py ADDR...` lists the functions that use all of them and `like.py VA...` the most similar matched ones.
- `dropscan.py VA:ARG` counts how each call site sets an argument. `dropadd.py` writes reviewed entries; the table belongs to lane 26.
- `contrib/permute/steps.py` with SRC=file: 90 seconds of it gave the first step for 0x140F83390 after hand-written forms had stalled at 0.91.

Lessons that hold for everyone are in `docs/MATCHING_LESSONS.md`: "Reload functions down to the last register", "PopcornFX named tables", "Components added to an entity",
"Item functions around the "has inventory" flag".
