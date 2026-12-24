# 0x140198410 scaled extra amount for a leveled widget

- Count is 1, or max((nLevel + 3) / 4, 1) when the object is enabled, nLevel > 4 and
  0x1401D87B0 returns false (the 0x140198310 condition).
- Returns floorf(parentScale * fScale * (n63C + n5BC)) * (count - 1); parentScale comes from
  0x140154A50 on pParent, or 1.0.
- The original keeps this in r8, the level in r9 and the float sum in xmm1 across the calls to
  0x1401D87B0 and 0x140154A50 (LTCG register allocation). Both callees are copied in as
  `static __declspec(noinline)` with their markers so MSVC knows they leave those registers alone.
  Declare them static noinline first and define them with a plain signature: the checker reads
  `static __declspec(noinline) float name(...)` on the definition line as a function named __declspec.
- The clamp is `n <= 1 ? 1 : n` (mov ecx,1; cmovle). `n > 1 ? n : 1` and an if give other code.
- 0x1415199D8 is floorf (the twin of ceilf at 0x141518C38 that subtracts 1 for negatives).
