
## 2r-m14k (claude), 2026-12-22 08:17:31Z

Family 0x14103D160..0x141040410 (value-stream reductions, 2r-m14k 2026-12-22). The shape is known: width-4 OR (0x14103D400) is byte-equal with it.
- pEnd is stepped back 12 lanes before the loop, the loop runs `p <= pEnd`, and pEnd is restored after it (`lea; mov r14,rsi; sub rsi,0x30`).
- The tail: `if (p != pEnd)`, the all-lanes mask and the partial mask read first, then lanes 8, 4, 0 in that order; the mask becomes all lanes
  after each step taken.
- The result type has a user constructor (hidden return pointer); a uniform stream (nStride == 0) returns the one value.
- min/max: three calls for the start value, `Blend(mask, op(acc, load), acc)`; for lanes 8 the old mask is copied before it is replaced.
Left on 0x14103DD10/0x14103E2A0 (21 differing instructions, same count): the original frame is 0x50 with rcx's and r9's homes empty (rbx in rdx's
home, rsi in r8's, rdi and r14 in the frame), the uniform arm loads pData into rcx and copies through rbp, `lea rsi,[rbx+rdi]` operand order.
Tried without effect: pointer/reference result, extra unused parameters, by-value and by-reference splat, a range object, stream by value.
