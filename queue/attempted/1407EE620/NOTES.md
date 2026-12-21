
## 2r-8hy5 (claude), 2026-12-14 12:32:00

# 0x1407EE620

Range release of 0x10-byte slots in [nFirst, nLast) (lock xadd, destroy through slot 0, then the free hook or
sub_1407E3030); same helper family as 0x1407E38B0, where nFirst was folded to 0. Best source differs in 2-3 bytes:
rdi is saved in the r8 home slot ([rsp+0x40]) in the original but in the rdx home slot ([rsp+0x38]) in ours
(0x1407EE620 also swaps base and index in one lea). The index form , with i running
from nFirst - nLast up to 0, reproduces everything else. Tried reference parameters, a local copy passed by
reference, and a fourth unused parameter.

Family: stack slot assignment (saved register home slot).

## 2r-whbo (claude), 2026-12-21 03:46:26Z

2r-whbo: drops the shared refs of 16-byte entries [nFirst, nEnd) (count nFirst-nEnd as a negative 64-bit counter,
release as in 0x140614050). candidate.cpp has the original's instructions in order apart from: the original copies
nEnd (`mov eax,r8d`) before the sign test and forms the start with `lea rdi,[rax+rsi]`, saves rdi at [rsp+0x40],
and aligns the loop top with a 4-byte nop (125 vs 133). A plain for loop, a long long index and three pointer
spellings give the same code.
