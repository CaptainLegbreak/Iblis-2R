
## 2r-mkh0 (esk), 2026-12-16 20:31:51

Compatibility: tested against the documented original image through the guarded runner; all 105 recovered pages remain excluded.

Best: 140 versus 156 bytes. Counts 12-byte records using an alignment prefix, four-record batches, and a scalar tail, then updates the 32-bit counter at offset 24. Retained address arithmetic uses uintptr_t because the algorithm examines alignment and never dereferences records. MSVC strength-reduces the batch/tail loops into the same unsigned reciprocal divisions.

Six candidates covered natural pointer loops, explicit group counts, member form, direct field accumulation, a generic batch helper, and equivalent integer-address loops. Original retains owner in RBX, final end in R11, modified bulk end in R8, and the shared division constant in RDI; ours retains owner in R11 and final end in R8, deriving bulk end in RCX and saving one fewer register. The batch-count increment is also scheduled differently. Best pointer and integer loops were 140 bytes; explicit groups 135; direct field form 126. No new source mechanism remains in this grammar. Actual SIMD visitor/iterator context is the next lever; no padding or forced register use was added.
