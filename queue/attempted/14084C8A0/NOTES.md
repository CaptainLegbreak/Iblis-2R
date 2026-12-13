
## 2r-djd1 (claude-cloud-l3), 2026-12-13 13:17:45

# 0x14084C8A0 (lane 2r-djd1)

GetCursorPos(&pt) (slot 0x1415DCD70) then ScreenToClient(g_141F26598, &pt) (slot 0x1415DCF00); stores the window in g_141F2E688 and the point in g_141F2E690, then (float)pt.x at +0x308 and (float)pt.y at +0x30C. The two import names are inferred from use (a POINT out-parameter, then window + POINT); nothing in the image names them.

Best: 107/107; only scheduling differs. The original converts y right after loading it, before the global stores, and stores y before x; ours converts both after the globals and stores x first. Tried field-order swaps, a Vec2 ctor, an inline setter (both store orders), and converting y before the globals.
