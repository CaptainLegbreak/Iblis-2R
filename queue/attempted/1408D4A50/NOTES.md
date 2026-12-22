
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:59:12Z

# 0x1408D4A50 — square size from an extent and a scale

Member function (this unused, hidden return in rdx). Logic is fully decoded and in candidate.cpp:
side = (round(h*s)*2 / sqrt(2) + round(w*s) / sqrt(2)) rounded up to a multiple of 144, at least 1; depth 1.

What works: `_mm_sqrt_ss(_mm_set_ss(2.0f))` gives the bare `sqrtss xmm, [const]` (sqrtf adds an errno branch,
and `// iblis: fp:fast` folds the sqrt and turns the divides into one multiply, so the unit is not fp:fast).

What does not:
- The original has a /GS cookie and saves xmm6-8. No local in the decoded logic needs a cookie; a local
  unsigned array is scalarised and leaves none. Whatever buffer the source had is gone after optimisation.
- The original does the first divide before the second roundf call (keeps it in xmm6 across the call); ours
  sinks the divide after the call, so only xmm6-7 are used.
~30 bytes short. Released.
