
## 2r-mkh0 (esk), 2026-12-16 22:36:29

Original copies296B to unused stack temporary then tail SetEvent. Natural snapshot is dead-code-eliminated to14B. Volatile aggregate initialization59B retains only empty two-block pointer/count loop, all memory moves still removed; not a faithful snapshot implementation and not adopted despite closer size. Explicit memcpy14B; compiler ReadWriteBarrier still14B. Volatile SIMD assignment fails C++ volatile __m128 assignment. Natural source retained instead of diagnostic empty loop. Missing original late aggregate-copy/interface context; do not invent observable calls to retain it. Guarded documented original image; recovered pages excluded.
