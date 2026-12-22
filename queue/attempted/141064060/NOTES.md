
## 2r-uct3 (claude), 2026-12-22 03:38:12Z

# 0x141064060 — sum of indexed triangle areas (half the cross-product length)

Best source: candidate.cpp (319 vs 324 bytes; prologue, xmm saves and frame equal; the loop body differs).

- Args: vertex stream {data +0, stride +0xC}, index count, index step, const unsigned short* indices.
- Per triangle: |cross(e1, e2)| with a length that starts from 0.0f (`addss x, xmm9` with xmm9 = 0), sqrt via
  `_mm_sqrt_ss` (sqrtf compiles to a call), total * 0.5f (constant at 0x141822520).
- The original loads index i+1 then i+2 (as (i+1)+1) then i; b and c go into registers and a is subtracted from
  memory (edges b-a, c-a), x term computed first. The best size/frame came from edges a-b, a-c and cross(e2, e1);
  edges b-a/c-a, explicit index locals, value copies, a pointer to the triangle's indices and four orderings of the
  cross terms (no effect) all compile differently.
- Family: expression order / register assignment. Hand back.
