
## 2r-whbo (claude), 2026-12-21 03:18:41Z

2r-whbo: the original keeps r8 (the parent) and r11 (zero) live across the GetRect call at 0x140667D53, which only
LTCG's knowledge of the callee allows (see the r10/r11 lesson). Our version also draws a /GS cookie from the
address-taken Rect locals, which the original lacks. Park as LTCG.
