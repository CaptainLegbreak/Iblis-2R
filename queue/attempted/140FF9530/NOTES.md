
## 2r-s48u (claude-cloud-l2), 2026-12-20 02:39:00

Converts 8 floats to halves (sign >> 16; denormal path shift = 113 - exp, 0 when > 31, + 0x1000; normal path v - 0x37FFF000; above 0x47FFEFFF sign |= 0x7FFF and v kept; result (r >> 13) | sign). The candidate's per-element conversion matches the original's body.
The original keeps the 8-iteration loop rolled (pre-check cmp rdx, rbx; jae, then one body), as PGO does for cold code; /O2 fully unrolls every form tried (pointer, byte-end, integer-address compare, no_vector). Likely needs a PGO-aware matcher pass.
