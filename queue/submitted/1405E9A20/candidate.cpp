struct Size_1405E9A20
{
    int nWidth;
    int nHeight;
};
Size_1405E9A20 sub_0000000140655D10();   // 0x0000000140655D10

struct Rect_1405E9A20
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;

    Rect_1405E9A20(int x, int y, int w, int h) : nX(x), nY(y), nWidth(w), nHeight(h) {}
};

inline int Min_1405E9A20(int a, int b) { return a < b ? a : b; }

// The part of the rectangle inside the screen; an empty rectangle stays empty, and one outside becomes 1, 1, 0, 0.
// 0x00000001405E9A20
Rect_1405E9A20 sub_00000001405E9A20(const Rect_1405E9A20& tRect)
{
    if (tRect.nX == 0 && tRect.nY == 0 && tRect.nWidth == 0 && tRect.nHeight == 0)
        return Rect_1405E9A20(0, 0, 0, 0);
    Size_1405E9A20 tScreen = sub_0000000140655D10();
    int nX = 0 > tRect.nX ? 0 : tRect.nX;
    int nY = 0 > tRect.nY ? 0 : tRect.nY;
    int nX1 = tRect.nX + tRect.nWidth;
    int nY1 = tRect.nY + tRect.nHeight;
    int nWidth = Min_1405E9A20(tScreen.nWidth, nX1) - nX;
    int nHeight = Min_1405E9A20(tScreen.nHeight, nY1) - nY;
    if (nWidth > 0 && nHeight > 0)
        return Rect_1405E9A20(nX, nY, nWidth, nHeight);
    return Rect_1405E9A20(1, 1, 0, 0);
}
