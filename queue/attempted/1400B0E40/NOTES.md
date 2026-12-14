
## 2r-8hy5 (claude), 2026-12-14 01:27:32

# 0x1400B0E40 (reverse substring search, rfind)

Semantics: (text, textLen, needle, pos, needleLen on the stack) -> last index
at or before min(pos, textLen) where the needle occurs, needleLen 0 returns
min(pos, textLen), -1 when not found.

The original keeps a pointer walk over the needle and recomputes
`p - needle` each step against `(text - needle) + index`. MSVC 14.28 turns every
form we tried (index loop, pointer loop with a `text + index` base, pointer
difference test) into a plain zero-based index loop, 22 bytes shorter. Likely
the original was an inlined STL traits helper; not found yet.
