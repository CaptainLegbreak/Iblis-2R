
## 2r-hhbb (claude), 2026-12-12 22:41:17

One of the open `cmp qword [cap], 0; jl` string-free family (docs/MATCHING_LESSONS.md, "Open: the sibling family").
Also tried here: signed `(long long)cap >= 0` guarded block and early return, a signed global, a String struct with
an inline destructor, a 63-bit capacity bitfield with a not-owned bit, and member early return. All give 63 B (the
right order plus an unreachable rbx restore) or 45/52/72 B; the original is 58 B.
