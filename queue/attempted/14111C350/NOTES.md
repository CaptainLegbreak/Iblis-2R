
## 2r-8hy5 (claude), 2026-12-21 03:51:33Z

# 14111C350 — lambda: clear *pFound unless map[ctx->id] (via 141145A50) holds a non-null value for *pKey

Key trick: define 141145A50 in the unit as `static __declspec(noinline)` (body from queue/matched) so `this`
stays in r11 across the call, as in the original. Best: candidate.cpp, 189 vs 180. The inlined second lookup
(fmix64 hash, chain walk) matches in shape, but our compiler then needs r11 for the map and saves `this` in rbx,
reads the buckets before the key, and aligns the loop with a nop. Original keeps map in r9, buckets in rdx and
reads the key first. Tried: hand-inlined body, an inline Find helper (outlined unless FindLink is forceinline).
