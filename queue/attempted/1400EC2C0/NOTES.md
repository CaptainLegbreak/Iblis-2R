
## 2r-s48u (claude-cloud-l2), 2026-12-22 07:32:07Z

# 0x1400EC2C0 (lane 2, chat 2r-s48u)
float f(owner, entry, target, id): builds a size from the target (kinds 2/4/5: whole numbers at info+0x10/+0x14,
others 16-bit values at info+2/+6 via inlined width/height helpers that re-check the kind; non-whole kinds with info
use 16.16 fixed point * 1/65536), then returns 0x1400EC3D0(owner, entry, &size, 0x1400EC670(?, entry), id).
0x1400EC670's first argument is never set at the call (it's only in build/ltcg_proved_args.json, not the reviewed table):
candidate for the verifier, 0x1400EC670 [0] (6 direct sites). candidate.cpp is exploratory (279 vs 258 after the proved
drop); the size branch layout is still off. Released.
