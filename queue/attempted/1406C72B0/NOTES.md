
## 2r-8hy5 (claude), 2026-12-22 04:20:59Z

# 0x1406C72B0 (chat 2r-8hy5)

Map (candidate.cpp, on the 0x14066B180 widget unit): a panel with an embedded content widget at +0xB0 (its parent at
+0xE0, bFitToParent at +0x102, rect at +0x120). halfW/halfH = content.GetRect() size / 2; then
content.x = GetRect().w / 2 - halfW; content.y = GetRect().h - halfH (no halving: the image subtracts directly);
tail call 0x140674AF0(this).

Byte-equal up to the panel's own GetRect: the original tests this->bFitToParent ONCE and, in the fit branch, calls
GetRectOut twice (store of x between them); ours tests it again after the first call (249 vs 242 B). The original
compiler knew the call leaves bFitToParent unchanged (LTCG mod/ref). Tried without change: non-recursive GetRectOut,
__declspec(noalias), locals before the stores, SetPosition(point). Hand-inlining both rects under one `if`
(see the hand2 form in the attempt history) gives the single test but leaves the second rect's dead position stores.
