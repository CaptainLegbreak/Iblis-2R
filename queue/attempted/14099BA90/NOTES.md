
## 2r-s48u (claude-cloud-l2), 2026-12-22 05:48:32Z

# 0x14099BA90 (render pass: record color target, queue barriers, flush)

candidate.cpp differs only in scheduling inside the two "special" barrier updates (the one at batch+0x1B0, reached
through an inline Special() that sets pSpecialUsed when null): the image stores the resource and the state and only
then reads the flags byte (`cmp byte [rdx+0x11],2`), ours hoists that read above the stores. The first barrier (array
entry by index) already matches. Needed and found: memset of the 16 bytes at +0x20 (one movups), the ternary as
`flags != 2 ? 1 : 3`. Tried: setters as inline methods, byte bitfields. Likely LTCG late inlining.
