struct Size_14057AE80
{
    int nWidth;
    int nHeight;
};
Size_14057AE80 sub_00000001405E63E0();   // 0x00000001405E63E0

struct Rect_14057AE80
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;

    Rect_14057AE80(int x, int y, int w, int h) : nX(x), nY(y), nWidth(w), nHeight(h) {}
};

inline int Min_14057AE80(int a, int b) { return a < b ? a : b; }

// The part of the rectangle inside the screen; an empty rectangle stays empty, and one outside becomes 1, 1, 0, 0.
// 0x000000014057AE80
Rect_14057AE80 sub_000000014057AE80(const Rect_14057AE80& tRect)
{
    if (tRect.nX == 0 && tRect.nY == 0 && tRect.nWidth == 0 && tRect.nHeight == 0)
        return Rect_14057AE80(0, 0, 0, 0);
    Size_14057AE80 tScreen = sub_00000001405E63E0();
    int nX = 0 > tRect.nX ? 0 : tRect.nX;
    int nY = 0 > tRect.nY ? 0 : tRect.nY;
    int nX1 = tRect.nX + tRect.nWidth;
    int nY1 = tRect.nY + tRect.nHeight;
    int nWidth = Min_14057AE80(tScreen.nWidth, nX1) - nX;
    int nHeight = Min_14057AE80(tScreen.nHeight, nY1) - nY;
    if (nWidth > 0 && nHeight > 0)
        return Rect_14057AE80(nX, nY, nWidth, nHeight);
    return Rect_14057AE80(1, 1, 0, 0);
}
