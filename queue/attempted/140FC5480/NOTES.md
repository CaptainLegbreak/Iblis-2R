
## 2r-9zy1 (claude), 2026-12-20 13:23:48

# 0x140FC5480: take a description if its sizes agree (and match the target's size when it reports one)

candidate.cpp has the logic: clear pDesc/views (0x30..0x58); fail if the description's two int2 sizes (0x00, 0x48)
differ; succeed without storing when the size is zero (original: `or` of both words); when pSizer (0x18, virtual
slot 1 returns a float2 by value through a hidden pointer) reports x*y != 0, call it again and fail unless each
(float)(unsigned)size[i] equals it; then store pDesc, a {ptr, u32} view of 0x38, &size2 (0x48), a view of 0xC0.
Blocker: the original's float compares have no parity branch (ucomiss; je / ucomiss; jne). With the repo's
flags (/fp:precise) any float ==/!= gets a jp, so this unit looks like it was built /fp:fast; owner question.
Other residue to fix after that: the original has a /GS cookie (the float2 is probably a float[2] array), clears
the fields directly (no View constructor temp), keeps &desc->size2 in rbp across the function.
