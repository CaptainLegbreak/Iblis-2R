
## 2r-38pl (claude-cloud), 2026-12-14 15:21:48

# 140823C20 lessons
- Frees buffer at +0x38 via sub_140BB4BD0()->Free, climbs to tree top from node at +0x18, calls sub_140BC4C30(node, &tree), frees self via default allocator.
- Stuck at DIFF 21: original keeps the climb loop unrotated (test at top, jmp at bottom). for(;;)+breaks, while(cond), while(pNext)+break and a goto form all come out rotated.
- Next idea: put the climb in a separate inline helper returning the node, or try a do/while with the null test hoisted.
