
## 2r-cz7q (claude), 2026-12-20 12:28:57

Row copy: (src, srcWidth, dst, dstWidth, rows) copies min(dstWidth, srcWidth) dwords per row and zero-pads the rest.
The zero-pad and the outer loop match (a zero-store loop becomes the original's memset with `and r8,~3`). The only
difference: the original's copy loop is unrolled by 4 (counter (n-4)/4+1, src pointer biased +8, then a remainder
loop indexed from the same counter); ours compiles to a plain loop (171 vs 271 B). Tried: int/size_t index,
`*pDst++ = *p++`, `pDst[x]` then `pDst += n`, while form, a single loop with `x < nCopy ? ... : 0`, a 4-byte struct
element, C++17. None unrolls. 93847's pair is exact (0x140AFA860) but no 93847 source exists.
