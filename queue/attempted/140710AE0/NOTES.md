
## 2r-q7hd (claude-cloud), 2026-12-19 23:20:08

Shape bounds: the extents' min/max as (x, y, z, 0) vectors (or the default vector in both when there are no extents),
each multiplied by the scale at +0, written to the out box and returned. 4 bytes short.
Got: an explicit out pointer (so the extents pointer is reloaded after the first store), vectors built through an
inline MakeVector(x, y, z, w) on a fresh __m128 (w = 0 goes to the stack slot), the default vector copied into a
local once. Left: the original multiplies by re-reading both box halves from memory after the branches join; ours
forwards them from registers (both paths' values are kept, `movaps xmm3, xmm4`). A Box::Scale member made no change.
