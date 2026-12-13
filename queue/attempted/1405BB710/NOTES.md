
## 2r-l7c7 (claude-cloud7), 2026-12-13 17:55:30

## 2r-l7c7, 2026-12-13
Uninitialised move of 0x38-byte entries. candidate.cpp gets every load and store right: an owning pointer at +0x10
(defaulted move through a small owner type), a two-float struct at +0x18 (gives the movsd pair), an int, and a
16-byte block at +0x24 (movups). What differs is the loop's address arithmetic: the original bumps the destination
right after the first store and addresses the rest as r10 + source (r10 = dest - first), with 16 bytes of loop
alignment padding. Tried: for with comma increment, the STL backout helper, post-increment placement, a separate
pNew pointer. None moved the induction variables.
