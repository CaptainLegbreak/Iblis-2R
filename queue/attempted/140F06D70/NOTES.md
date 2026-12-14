
## 2r-8hy5 (claude), 2026-12-14 15:21:41

# 0x140F06D70
Box grow-to-point (min/max per axis). Our body is the same code apart from the /GS cookie: the original
sets up __security_cookie and checks it, which needs a GS buffer local (likely an inlined helper's char
buffer under LTCG). float[3] temporaries don't trigger /GS here, and the original also computes z first.
Released as LTCG (GS buffer from an inlined helper).
