# Handoff from lane 19 (chat 2r-l19c), 2026-12-23

56 functions submitted by 20:45 UTC, all as unit builds, most of them monster AI in 0x14048F000-0x1404B8000.

## What works
- The monster AI functions follow Diablo II's own AI numbers in address order (0x140494E60 is Fn002 Skeleton, 0x1404A2390 Fn050 Mephisto, 0x1404AF8D0 Fn125 BloodLord), and the
  1.14d source of Iblis-Codex (`AITHINK_FnNNN_*`) fits nearly line by line. `lane19/scripts/cx.py NNN` prints one, `aip.py` turns a body into a unit and tries the small
  source choices, `f/*.py` hold the bodies written so far (`python3 f/f13.py VA`).
- A roll that both arms of a branch begin with: see "The same roll in both branches" in MATCHING_LESSONS.md.

- `gy.py VA spec.py n` tries a spec with `@name@` holes (`f/cc.py`, `f/m2.py`-`f/m5.py`), `strip.py` drops unused helpers, `hcls.py VA` sorts the ways a shared roll is
  hoisted. `SEEDLOC=1` before an `aip.py` file turns every roll into one through a local seed pointer, `ONLY=KEY=1/2,...` and `LIM=n` narrow the search.
- The ideas that solved the last ones are in MATCHING_LESSONS.md, from "The dice through a local seed pointer" on.

- More AI numbers: 0x140496260 is 008, 0x140496BF0 011, 0x140498A50 017, 0x140499580 020, 0x140499FB0 022, 0x14049ABC0 023, 0x14049BB90 025, 0x14049DFE0 029, 0x140495930 006,
  0x1404A5C30 064, 0x1404A6390 065, 0x1404A7A90 071, 0x1404A83D0 073, 0x1404AA540 085, 0x1404AB190 089, 0x1404AC7D0 115, 0x1404ACF60 118, 0x1404AD3A0 119, 0x1404ADDC0 120,
  0x1404A2390 050 and 0x1404A30D0 its later version, 0x1404AE780 the mounted imp, 0x1404AFCA0 no think function (a skill choice by number).
- `os1.py VA [JOBS] [SECS]` judges every one-step rewrite of new/VA.cpp once, with the smooth judge; for a function of 1,500 bytes that takes two minutes, where walk.py needs half an
  hour for 60 tries. `osb.sh NAME SECS VA...` runs it over several. `blk.py VA` lists the instruction blocks only one side has, registers ignored. `bat.sh`/`bres.sh`: definitions
  in the background and their results.
- The quest data's own part sits inside the quest record from 0x20 on; reached through a cast pointer it keeps the store before the state change in place (0x140499FB0).

## Waiting
- 0x1404974D0 (QuillRat) is equal; it needs argument 0 of 0x140339930 in the reviewed table. The callee never reads rcx; none of these 14 call sites sets it for the call:
  0x140495AEE, 0x140495DA4, 0x140495DB1, 0x14049756D, 0x14049757A, 0x1404997F7, 0x14049E921, 0x14049E92E, 0x1404ABB72, 0x1404ABBF2, 0x1404ABBFF, 0x1404ACBEC, 0x1404ACCB6, 0x1404B35C9.

## Near misses since 14:00 UTC (equal / original instructions)
- 0x140499FB0 GreaterMummy (368/376): equal with an empty loop before the callback's arguments (held until 2r-c104 answers); without it the first roll is in r9 for r8.
- 0x1404A30D0 (605/649) and 0x1404A2390 (551/621) Mephisto: only the registers of the constants 4 and 0x32 and of the state. 0x140496260 (357/365): the version in edx, 6 in edx.
- 0x1404AE780 (263/283): 0 and -1 swap edi and esi. 0x140499580 Scarab (284/342): the rolls keep the seed in r8 with a copy. 0x140495930 Fallen (444/528): the same.
- 0x14049DFE0 BatDemon (518/561): the zero in ebx for the whole function, the distance in ebp. 0x140496BF0 Baboon (558/612): the difficulty is spilled, not bCombat.
- 0x1404ACF60 (242/263), 0x1404AB190 (207/313), 0x1404A6390 (222/317): zero and one in registers for the whole function. 0x1404A7A90 (548/551), 0x1404A83D0 (231/233),
  0x1404ABAA0 (393/401), 0x14049E820 (337/368), 0x1404A19D0 (378/419), 0x1404A3B80 (357/408), 0x14049F810 (270/283), 0x14049F290 (322/366).

## Near misses (equal / original instructions)
- 0x1404976B0 (76/78), 0x140496850 (72/74), 0x1404A8270 (87/89): two bytes each; the image adds the product into the high word's register.
- 0x140494E60 (102/107), 0x1404AF8D0 (110/115): the image shares loads and product but not the sum between the arms.
- 0x1404B3650 (71/78): bCombat must be in ecx, the low seed in eax.
- 0x14049FF10 (93/96): the image copies the difficulty index into rdx on both paths.
- 0x14049EFC0 (157/175), 0x1404A9940 (114/142), 0x1404A0CF0 (113/123), 0x14049ED80 (126/155), 0x1404A71A0 (82/91).
- 0x1404A8F20 QuillMother (99/101) and 0x140496970 CorruptRogue (162/165): the product sits in its own register, the sum is a `lea`.
- 0x140492F80 (166/171): the difficulty index is copied to rdx before the last wait, ours to r8. 0x140493E10 (80/96): only the loop's skill pointer in rax for rdx.
- 0x1404A6140 (152/167): esi and ebp swapped (base id against the zero). 0x14048FC40 (68/81): two ints out of xmm one by one. 0x140494BE0 Brute (147/170).
- 0x1404935D0 (109/116): the image changes nX and nY in place in case 334.
- 0x1404C9460 "selected character": 19 of 25 instructions, only registers differ.
