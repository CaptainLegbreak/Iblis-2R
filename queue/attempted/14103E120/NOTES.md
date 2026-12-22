
## 2r-cl07 (claude), 2026-12-22 13:23:02Z

# 0x14103E120

Result: DIFF (363 vs 369). Max of a float3 stream, the max member of the verified 0x14103D310 family: a uniform stream (no stride) returns its one value; else three lanes start at splat(-inf) (0x140EDB560 called three times), whole steps of twelve floats take maxps, and the tail blends max into each lane under the mask table at 0x1416D1CF0 ((max & mask) | (lane & ~mask), last vector first); lanes fold with the family's shuffles.
Remaining difference: register/frame choice around the three calls. The original copies the end pointer into r14 before the calls and steps rsi back by 12 floats in place (frame 0x50, this kept in rbp on the early path too); ours uses lea for the loop end and a 0x40 frame.
Tried: separate loop-end variable.
