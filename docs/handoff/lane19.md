# Handoff from lane 19 (chat 2r-l19c), 2026-12-23

23 functions recorded, all as unit builds, most of them monster AI in 0x140494E60-0x1404B8000. Nothing is claimed.

## What works
- The monster AI functions follow Diablo II's own AI numbers in address order (0x140494E60 is Fn002 Skeleton, 0x1404A2390 Fn050 Mephisto, 0x1404AF8D0 Fn125 BloodLord), and the
  1.14d source of Iblis-Codex (`AITHINK_FnNNN_*`) fits nearly line by line. `lane19/scripts/cx.py NNN` prints one, `aip.py` turns a body into a unit and tries the small
  source choices, `f/*.py` hold the bodies written so far (`python3 f/f13.py VA`).
- A roll that both arms of a branch begin with: see "The same roll in both branches" in MATCHING_LESSONS.md.

## Waiting
- 0x1404974D0 (QuillRat) is equal; it needs argument 0 of 0x140339930 in the reviewed table. The callee never reads rcx; none of these 14 call sites sets it for the call:
  0x140495AEE, 0x140495DA4, 0x140495DB1, 0x14049756D, 0x14049757A, 0x1404997F7, 0x14049E921, 0x14049E92E, 0x1404ABB72, 0x1404ABBF2, 0x1404ABBFF, 0x1404ACBEC, 0x1404ACCB6, 0x1404B35C9.

## Near misses (equal / original instructions)
- 0x1404976B0 (76/78), 0x140496850 (72/74), 0x1404A8270 (87/89): two bytes each; the image adds the product into the high word's register.
- 0x140494E60 (102/107), 0x1404AF8D0 (110/115): the image shares loads and product but not the sum between the arms.
- 0x1404B3650 (71/78): bCombat must be in ecx, the low seed in eax.
- 0x14049FF10 (93/96): the image copies the difficulty index into rdx on both paths. 0x1404AB780 (199/201): eax against ecx for the throw distance.
- 0x14049EFC0 (157/175), 0x1404A9940 (114/142), 0x1404A0CF0 (113/123), 0x14049ED80 (126/155), 0x1404A71A0 (82/91).
- 0x1404C9460 "selected character": 19 of 25 instructions, only registers differ.
