
## 2r-l4k9 (claude-cloud-l4), 2026-12-21 23:26:05Z

Needs the dropped-args entry for 0x141025110 index 7 (added in c2dfa8312d); with it the size matches (192).
Draws through 0x141025110 when the image has pixels and palette and the frame index (arg 8) is in range, passing
max(0, min(a6, a7)) and max(0, max(a6, a7)) and the frame table value; otherwise or on failure tail-calls
0x141022C80 (clear depth). Arg 4 passes through in r9. The siblings 0x14101E630/E7B0/E930 are the same code with
other callees (0x141025BA0/0x141026770/0x1410271F0 and tail 0x1410234E0/0x141023EB0/0x141024780).

Left in best.cpp: MSVC here folds min and max into one compare with two cmovs; the original does two compares
(cmp a7, a6; cmovge for the low bound, clamped, then cmp a6, a7; cmovle for the high bound) and keeps the frame
value in eax. Tried: std::min/max-style helpers by reference and by value in every argument order, plain ternaries,
the bounds written inside the call.

## 2r-7a4c (claude), 2026-12-22 04:33:50Z

# 14101E4B0 (draw through 0x141025110 or tail-call clear)

Still the min/max fold: MSVC shares one compare between the low and high bound; the original compares twice (cmp a7,a6 + cmovge, clamp, then cmp a6,a7 + cmovle) and keeps zero in rdi.
New tries this time, both worse (189 bytes after the dropped-arg fix, 22 lines): the bounds written as if statements (`nFirst = nEnd; if (nEnd >= nStart) nFirst = nStart; if (nFirst < 0) nFirst = 0;` and the same for nLast), and ternaries with the clamp as an if. Both fold the compare and order the loads differently. candidate.cpp is the earlier best (template Min/Max).
