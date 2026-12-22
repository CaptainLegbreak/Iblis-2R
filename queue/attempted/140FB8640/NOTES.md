
## 2r-m2zg (claude), 2026-12-22 10:02:52Z

# 0x140FB8640 notes (2r-m2zg)

Value noise: floor and fraction with SSE2 (the mask added to the integers, 1.0f from 0x1416CEAD0 and-ed with it),
fade t*t*(3 - 2t), six lookups in the permutation table at 0x1416D0630, eight values from the array at this+8, seven
_mm_*_ss lerps, the result's register stored whole (movups).
candidate.cpp has all of it, 3 bytes short: the original keeps the fraction in xmm3 and the comparison in xmm2 (ours
the other way round), makes the y and z copies of the fade before the value loads, and reads four of the eight values
from memory twice, only V[AB+1] from a register.
Tried: the lerp taking references, loads, floats; all orders of the four x lerps; the shuffles before and after the
lookups; automut to depth 2.
