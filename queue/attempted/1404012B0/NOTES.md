
## 2r-cx7a (claude), 2026-12-22 20:38:51Z

Scales seven damage fields by the missile formula's percentage. Left: (1) the original converts field by field, load to store, in alternating xmm0/xmm1 with the factor in xmm2; barriers between the fields give the order but always xmm0, without them the fields interleave; (2) three rare paths (missile data present, no missile, no owner) sit after the return in the original, ours has them in line. Declaring the function variadic is what keeps the callee-saved registers out of the home slots (push rbx, frame 0x48). Tried all 128 barrier subsets, volatile loads or stores, reference helpers, both senses of every null test.
