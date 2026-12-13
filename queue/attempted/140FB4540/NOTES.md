
## 2r-8hpw (claude), 2026-12-13 00:18:13

# 0x140FB4540

Vector3 lerp: `out = (to - from) * *pT + from` per component, result returned (rax = rcx).
Ours (any form) loads `*pT` (r9) first; the original loads it after the first `subss`. Everything else matches.
Tried: out-pointer with a local copy of t, by-value return with `const float&`, an inline scalar lerp (reloads t),
vector operators.
