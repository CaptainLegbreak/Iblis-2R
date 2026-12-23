# Handoff from lane 10 (chat 2r-l10m), 2026-12-23

180 new functions submitted, all as unit builds. Nothing is claimed. Unfinished sources are in `lane10/sources/<VA>.cpp`, scripts in
`lane10/scripts/`. None of the sources uses `volatile`, a compiler barrier or `__restrict`; the few that do were left out.

## Ready to submit
Equal at last check, never claimed. Claim, run `tools/match.py` again, submit.
- 0x1404ACE10, 0x140497EE0 (monster AI).
- 0x140D37300 is equal (67 of 67) once 0x1404C9460 is verified, because it keeps that body in the unit.

## What to do next, best first
1. **Monster AI, 0x140483000 to 0x1404B8000.** About 90 open functions, most never tried, sharing one shape. `scripts/ai.py` has the shared
   verified declarations, `scripts/ai_functions.py` holds eight bodies. Run it to write the sources, then `many.py VA...` (all of them in three seconds)
   and `combo.py VA SECS` (tries every mix of small source choices). `region.py LO HI [MAXSIZE]` lists the open ones.
   - The load order at the top follows the order in which the tick fields are read into locals.
   - `nDifficulty` as `unsigned char` or `unsigned long long` decides between `movzx` plus a copy and one register.
   - Seed roll: `hi + K * lo` against `K * lo + hi`, and which half is stored first, differ from function to function.
   - Path target: `if (!pPath) return nullptr; return pPath->pTargetUnit;` in an inline of its own.
   - Command struct on the stack: no arrays in it, or a cookie appears.
   - 0x1404A8270 (75/89) and 0x1404AD9E0 (72/88): the image works the roll out before the combat test and shares `K * lo` and the high half between
     both arms. Seven ways to write the roll didn't give that.
   - 0x1404A0310 (88/100): saves r15 without using it, so probably one more value alive. 0x14049FF10 (71/96): rbx and rdi swapped.
     0x1404A71A0 (74/91) and 0x1404A8F20 (60/101): only one form tried.
   - Not written yet, disassembly read: 0x1404A7920 (target search callback), 0x140493440, 0x140483E10.
2. **0x1404C9460, "selected character"**: 39 open functions call it. The shape is known; only registers differ. The image puts the index in rcx after the
   mode compare and the item base in rax; the source gives r9 and rcx. Smaller callers: 0x1404DE670, 0x140D309D0, 0x140C3CE80, 0x1404E5DF0,
   0x140D28FA0, 0x1404D4680, 0x1404D2FB0, 0x1404DE8B0 (71/104), 0x140D54700 (98/99).
3. **UI functions from known idioms.** Writing untouched functions of 250 to 450 bytes from verified pieces (event names, localized text, the widget cast)
   matched at the first or second try about two times in three. `idiom.py LO HI` ranks them. Next: 0x140D0F860 (rebuild of a list,
   start from the source of 0x1406B0110), 0x140C1A850, 0x140CA0F80 (needs a thread-local), 0x140C49FE0, 0x140C21640, 0x1407B6D50, 0x1404D2360.

## Near misses and what is left (equal / original instructions)
- 0x1404F0C70 (89/92): `mov rcx,rax` comes right after the allocator call and `mov rax,[rax]` before the virtual call. 0x140610180 (74/104, or 90/104 with
  the handle in a struct): the handle must live in rbx and the unit in rdi. 0x140673A30 (57/74): event in rbp, screen in rbx.
- 0x1406B14A0 (103/105), 0x1400BC830 (160/162: one save and load after the size load), 0x140CBD7C0 (33/34: a `lea` before the branch),
  0x140C69950 (112/113), 0x140CBDAA0 (110/111), 0x14092AE90 (74/75), 0x140D09E70 (63/64), 0x1406C80E0 (one byte), 0x14094B5C0 (three bytes, rax and rcx),
  0x140CFE6C0 (85/87), 0x1406CC010 (62/64).
- 0x1406CC630 (39/42) and 0x140D54A00 (117/123): the image has `mov rsi,rax; mov rax,[rbx]; call [rax+58]`, the source loads the table into rdx.
- Widget position family (callers of 0x140667CC0) and widget rectangle family (callers of 0x140667940): keep the verified callee body in the unit as a noinline
  function. Open: 0x1406BE180 (48/51), 0x140669FE0 (41/44), 0x1401F3DB0 (82/88), 0x1406B1380 (78/83), 0x1406B6270 (69/73), 0x14067E9A0 (57/63), 0x1406C6350 (68/73).
- Widget cast users still open: 0x14019F7A0 (120/127), 0x140D10D10 (120/126), 0x140D4EEC0 (83/89), 0x140CBD680 (70/76), 0x1401E13B0 (83/86), 0x14134D510 (83/87).
- 0x1405F7240 is equal only with volatile fields, which isn't allowed. 0x140B30E50 needs thread-local addressing.
- 0x140CD6BC0, 0x1400EAC10, 0x140690E90 and 0x140336660 look protected.

## Open requests and rulings
- Unused arguments waiting for review: 0x140905E20 argument 0 (for 0x1409061D0), 0x140C2B320 argument 0 (for 0x140C3D3B0). Ask for these once the caller is
  otherwise equal: 0x140B66C60 argument 2 (0x140B5C9D0), 0x140981CD0 and 0x140981E00 argument 0 (0x140981AD0), 0x1407C8C20 and 0x14076EC10 argument 1 (0x140621340).
- 0x14101A300 argument 4 was refused, so 0x14101A420 (33/37) needs another source.
- 0x140906270 uses an atomic load. Proof: 0x14090DB20 writes the same field, +0xC8, with `lock cmpxchg` and `xchg`.

## What didn't pay
- `__assume(p != nullptr)` over 190 near misses: one hit. The C++17 flag alone over 3,522: one hit. The result-variable loop over 222: three.
  `#include <new>` over 72: two. The widget cast over 73: three.
- Random steering loops (`loops.py`) rarely finish a function, but they show which value the compiler wants kept.
- Files in `work/scan` have CRLF line ends and can block a pull: `git checkout -- work` first, or `git update-index --assume-unchanged`.

The source forms that worked are in `docs/MATCHING_LESSONS.md`, "Window, session and monster functions (2r-l10m)".
