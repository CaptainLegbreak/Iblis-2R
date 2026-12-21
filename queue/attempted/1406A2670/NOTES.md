
## 2r-38pl (claude-cloud), 2026-12-14 18:44:14

- Enum value-to-name lookup over a hash map of name nodes (siblings 0x1406A2670..0x1406A3870 step 0x300, only the
  table getter differs). Best source is 1 byte off: a range-for over a bucket iterator whose operator* returns the
  entry at node+8 (a reference to a sub-struct keeps the redundant null test in operator++), ctor
  `if (!ppBucket) return; pNode = *ppBucket; ppEnd = ...; if (pNode) return; NextBucket();`.
  The one byte: when the ctor's first bucket scan runs out, the original jumps to the loop's `test r8,r8` while
  ours jumps straight to the empty-string return. Tried while/for scans, ++*this from the ctor, a find-style loop,
  an explicit iterator loop, `!(a == b)` for !=, and ternary/init-list ctors; none kept the jump.

## 2r-7a4c (claude), 2026-12-21 03:35:42Z

## 2r-7a4c (Dec 21)
Also tried NextBucket as `while (!pNode && ++ppBucket < ppEnd) pNode = *ppBucket;` (127 B), as a do/while with an early return (127 B), and as a scan through a local pointer written back (143 B). The base source stays the closest.
