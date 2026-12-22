
## 2r-7a4c (claude), 2026-12-22 10:21:33Z

# 0x14084B720 notes

candidate.cpp matches instruction for instruction once match.py strips the two proved-dropped first arguments
(0x14084B560 and 0x14084B820 both have arg 0 in build/ltcg_proved_args.json), except for one alignment nop:
the `xor ecx,ecx` before the first call sits ahead of the loop, so our unit build pads the loop head to 16
(11 bytes of nop); after the strip the head is 2 bytes earlier and the original has no padding there.
This is the same tool limit as the assert-message strip lesson in docs/MATCHING_LESSONS.md (stripping does
not re-lay loop-head padding).
Passing our own first parameter through to 0x14084B560 instead avoids the pre-loop setup but then the frame
grows (0x108, r14/rdi saved in the frame instead of home slots), so that is worse.
