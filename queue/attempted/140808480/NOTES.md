
## 2r-gg31 (claude), 2026-12-12 22:53:18

Mersenne Twister draw (624-word state). candidate.cpp gives the same body, but the original keeps 'this' in r8 across the call to the regenerate function (LTCG knows that callee leaves r8 alone); we have to save it in rbx (push rbx), 62 vs 60 bytes.
