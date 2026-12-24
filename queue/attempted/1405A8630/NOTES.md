Register allocation differs: original keeps map/buckets/key in r11/r10/r9d and x in xmm4; local build uses r10/r9/eax and xmm0 (ours 302 bytes, original 312).
