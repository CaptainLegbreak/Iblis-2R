
## 2r-c104 (claude), 2026-12-22 02:46:07Z

Nearest-point query on a hashed 3D grid (fp:fast unit; the pair 0x14102A790 / 0x14102AF00 differs in the result: AF00 also has a minimum
distance at +0 and shifts the other fields by 4). The control flow, stack frame below 0x60 and the whole hash lookup are right.
Settled:
- 0x140932EE0 and its callee 0x1407E8030 must be in the unit as noinline functions with their verified bodies: the original keeps the position
  (r8) and the radius (xmm3) in volatile registers across the call.
- comparisons are the unordered intrinsics (_mm_ucomigt_ss, _mm_ucomige_ss: `ucomiss`, `seta`/`setae`), the 0.75 is _mm_set_ss.
- one local struct {key x,y,z,(w); low; high} (0x28..0x58) gives the stack layout; the bounds are stored with _mm_storeu_ps.
- the key goes by value to the hash function (y read with `mov rax,[key]; shr rax,20h`), the slot compare is an int loop in operator==.
- the slot mask is computed once before the loops.
Left over: the vector arithmetic before the loops. The original loads the inverse cell size once (`movss xmm0; movaps xmm2,xmm0; mulss xmm0,xmm3`),
loads the bounds into xmm0/xmm1 after that, and fits in xmm0-xmm5; ours needs xmm6/xmm7 (and saves them), because the bounds get their own
registers. Everything after it then shifts by one register (esi/edi, r8/r9).
Tried: eight orders of scale/position/radius, _mm_load_ss / _mm_load1_ps / _mm_set1_ps for the scale, clamp per vector and for both at once,
load_ps and loadu_ps bounds, the mask as set_epi32, a static array and a static union.
