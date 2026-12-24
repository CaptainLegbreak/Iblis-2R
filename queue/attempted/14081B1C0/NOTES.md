
## 2r-l40k (claude), 2026-12-24 03:28:00Z

# 0x14081B1C0 (2r-l40k): sort an array of {int key, 16 bytes} by key, drop repeated keys, resize

best.cpp: std::sort via 0x1408522D0 (depth = count), MSVC's std::unique (adjacent_find, then the copy loop) and a
resize that shrinks or grows through 0x14081B620 with default-constructed items. 390 vs 394 bytes. Left:
- the grow loop's zero fill: the original keeps a second pointer at item+0xC (`lea rcx,[rax+0Ch]`, store through
  `[rcx-1Ch]`), as if the default constructor zeroes a subobject at +0xC; ours zeroes item+4 directly. A payload with
  a constructor changes the copies in the unique loop, so it has to stay trivially copyable.
- the sort call's end pointer is `lea rdx,[r9+rcx]` in the original, `[rcx+r9]` in ours.
