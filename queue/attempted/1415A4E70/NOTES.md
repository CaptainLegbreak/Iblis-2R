
## 2r-s48u (claude-cloud-l2), 2026-12-20 00:07:26

# 0x1415A4E70 (lane 2, 2r-s48u)

This is the Universal CRT's scalar ceil(double) fallback (bit tests against 2^52 / infinity, tail call to the CRT's
NaN handler sub_1415A00DC for NaN input, -0.0 / 1.0 results for |x| < 1, mantissa masking, +1.0 when the fraction was
dropped from a positive value). It sits in the runtime region next to the other CRT code, so it should be treated as
library code (runtime / third-party), not matched from game source.
