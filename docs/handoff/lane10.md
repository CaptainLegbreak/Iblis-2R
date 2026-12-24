# Handoff from lane 10 (chat 2r-l10m), 2026-12-23

180 new functions submitted, all as unit builds. Nothing is claimed. Unfinished sources are in `lane10/sources/<VA>.cpp`, scripts in
`lane10/scripts/`. None of the sources uses `volatile`, a compiler barrier or `__restrict`; the few that do were left out.

## Ready to submit
Equal at last check, never claimed. Claim, run `tools/match.py` again, submit.
- 0x1404ACE10, 0x14044C600 (monster AI).
- 0x140CB3EF0 is equal (67 of 67) once 0x14047D030 is verified, because it keeps that body in the unit.

## What to do next, best first
1. **Monster AI, 0x140483000 to 0x1404B8000.** About 90 open functions, most never tried, sharing one shape. `scripts/ai.py` has the shared
   verified declarations, `scripts/ai_functions.py` holds eight bodies. Run it to write the sources, then `many.py VA...` (all of them in three seconds)
   and `combo.py VA SECS` (tries every mix of small source choices). `region.py LO HI [MAXSIZE]` lists the open ones.
   - The load order at the top follows the order in which the tick fields are read into locals.
   - `nDifficulty` as `unsigned char` or `unsigned long long` decides between `movzx` plus a copy and one register.
   - Seed roll: `hi + K * lo` against `K * lo + hi`, and which half is stored first, differ from function to function.
   - Path target: `if (!pPath) return nullptr; return pPath->pTargetUnit;` in an inline of its own.
   - Command struct on the stack: no arrays in it, or a cookie appears.
   - 0x1404A8270 (75/89) and 0x140462100 (72/88): the image works the roll out before the combat test and shares `K * lo` and the high half between
     both arms. Seven ways to write the roll didn't give that.
   - 0x1404A0310 (88/100): saves r15 without using it, so probably one more value alive. 0x14049FF10 (71/96): rbx and rdi swapped.
     0x1404A71A0 (74/91) and 0x1404A8F20 (60/101): only one form tried.
   - Not written yet, disassembly read: 0x1404A7920 (target search callback), 0x140447B70, 0x140438770.
2. **0x14047D030, "selected character"**: 39 open functions call it. The shape is known; only registers differ. The image puts the index in rcx after the
   mode compare and the item base in rax; the source gives r9 and rcx. Smaller callers: 0x140491E90, 0x140CADB70, 0x140BC1A50, 0x1404996B0,
   0x140CA6360, 0x140487F60, 0x1404868B0, 0x1404920D0 (71/104), 0x140CD04A0 (98/99).
3. **UI functions from known idioms.** Writing untouched functions of 250 to 450 bytes from verified pieces (event names, localized text, the widget cast)
   matched at the first or second try about two times in three. `idiom.py LO HI` ranks them. Next: 0x140C8CF00 (rebuild of a list,
   start from the source of 0x140640950), 0x140B9FB80, 0x140C25470 (needs a thread-local), 0x140BCEBB0, 0x140BA6970, 0x140747040, 0x140485C70.

## Near misses and what is left (equal / original instructions)
- 0x1404A3C70 (89/92): `mov rcx,rax` comes right after the allocator call and `mov rax,[rax]` before the virtual call. 0x1405A11A0 (74/104, or 90/104 with
  the handle in a struct): the handle must live in rbx and the unit in rdi. 0x140604180 (57/74): event in rbp, screen in rbx.
- 0x140641CE0 (103/105), 0x1400A58C0 (160/162: one save and load after the size load), 0x140C424B0 (33/34: a `lea` before the branch),
  0x140BEE500 (112/113), 0x140C428C0 (110/111), 0x1408B98C0 (74/75), 0x140C879D0 (63/64), 0x140658780 (one byte), 0x1408D9C90 (three bytes, rax and rcx),
  0x140C7B8C0 (85/87), 0x14065C5F0 (62/64).
- 0x14065CC10 (39/42) and 0x140CD07A0 (117/123): the image has `mov rsi,rax; mov rax,[rbx]; call [rax+58]`, the source loads the table into rdx.
- Widget position family (callers of 0x1405F8380) and widget rectangle family (callers of 0x1405F8000): keep the verified callee body in the unit as a noinline
  function. Open: 0x14064E9D0 (48/51), 0x1405FA6A0 (41/44), 0x1401B15D0 (82/88), 0x140641BC0 (78/83), 0x140646AC0 (69/73), 0x14060F010 (57/63), 0x140656A70 (68/73).
- Widget cast users still open: 0x1401642A0 (120/127), 0x140C8E300 (120/126), 0x140CCB130 (83/89), 0x140CBD680 (70/76), 0x14019EB30 (83/86), 0x1412C5FA0 (83/87).
- 0x1405883E0 is equal only with volatile fields, which isn't allowed. 0x140AB6E90 needs thread-local addressing.
- 0x140CD6BC0, 0x1400D3210, 0x140621370 and 0x1402EC260 look protected.

## Open requests and rulings
- Unused arguments waiting for review: 0x140894810 argument 0 (for 0x140894BC0), 0x140BB0430 argument 0 (for 0x140BC1F80). Ask for these once the caller is
  otherwise equal: 0x140AECCF0 argument 2 (0x140AE2A70), 0x14090F130 and 0x14090F260 argument 0 (0x14090EF30), 0x140757EE0 and 0x1406FEF10 argument 1 (0x1405B19F0).
- 0x140F96030 argument 4 was refused, so 0x140F96150 (33/37) needs another source.
- 0x140894C60 uses an atomic load. Proof: 0x14089C500 writes the same field, +0xC8, with `lock cmpxchg` and `xchg`.

## What didn't pay
- `__assume(p != nullptr)` over 190 near misses: one hit. The C++17 flag alone over 3,522: one hit. The result-variable loop over 222: three.
  `#include <new>` over 72: two. The widget cast over 73: three.
- Random steering loops (`loops.py`) rarely finish a function, but they show which value the compiler wants kept.
- Files in `work/scan` have CRLF line ends and can block a pull: `git checkout -- work` first, or `git update-index --assume-unchanged`.

The source forms that worked are in `docs/MATCHING_LESSONS.md`, "Window, session and monster functions (2r-l10m)".
