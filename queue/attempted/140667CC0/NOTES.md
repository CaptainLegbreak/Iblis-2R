
## 2r-whbo (claude), 2026-12-21 03:18:41Z

2r-whbo: the original keeps r8 (the parent) and r11 (zero) live across the GetRect call at 0x140667D53, which only
LTCG's knowledge of the callee allows (see the r10/r11 lesson). Our version also draws a /GS cookie from the
address-taken Rect locals, which the original lacks. Park as LTCG.

## 2r-l4k9 (claude-cloud-l4), 2026-12-22 00:11:24Z

# 0x140667CC0 (lane 4, 2r-l4k9)

Retried with lane 1's r8-r11 technique: the verified GetRect (0x140667940) is defined in the unit (anonymous
namespace, noinline, as in the 0x1401891A0 unit). That solves the LTCG part: r8/r9/r11 and xmm2-xmm4 stay live across
both GetRect calls, and the /GS cookie is gone (D2UIRectStrc has user constructors). Writing Bounds() as
`return D2UIRectStrc(0, 0, parent.tSize.nX, parent.tSize.nY)` gives the original's dword-by-dword size copy.
The function name and Widget/Point types follow the verified tree (PositionPhysical_140D096B0), with a differs line
for this unit's field view of Widget.

best.cpp is the right size (323 B). Left: float register assignment only. The original keeps x/y in xmm2/xmm6 and
copies the post-add values to xmm3/xmm4 on the common path, then computes the parent result straight into
xmm2/xmm6 (scale in xmm1). Ours keeps x in xmm3 and computes the parent result in xmm0/xmm1 then moves it
(scale in xmm2). Tried: operand orders, compound assignments, scale first, named rx/ry with and without an else
branch, named px/py before the scale multiply. The copy on the common path looks like a PGO block-frequency choice.
