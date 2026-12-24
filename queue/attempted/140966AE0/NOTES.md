
## 2r-lanes0406-esk (esk), 2026-12-16 19:17:39

Original-image compatibility: all brief/match/submit operations use iblis_original_image.py; original dump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c, uncovered/recovered pages excluded.

Eight bounded scratch variants: initial signed-size implementation259 B, unsigned formal with signed validation258 B, explicit allocation out-pointer helper257 B. Common pointer-window tail270 B current, vs target280 B. Separate callback tail253 B. Closest current has correct stream layout, callback declaration from matched9D9670, inferred memory interface8 Allocate/10 Free; no direct/inlined callee unknown. Original zeroRBP/window-start retained across calls and sizeESI; ours zeroEDI/sizeEBP and errorESI. It shrinkwraps memoryR14/R15 saves differently. Several flat/source helper decompositions tried, no exact. Verified signed validation is only allocation size cast; bounds and pointeradd use unsigned32 size. Short read frees data, sets pData/startnull, updates position byactualread and returns55.
