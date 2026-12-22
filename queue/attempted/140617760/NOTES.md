Register allocation differs: original keeps map/buckets/key in r11/r10/r9d and x in xmm3; local build uses r10/r9/eax and xmm0 (ours 286 bytes, original 296).
