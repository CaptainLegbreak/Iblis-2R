struct Point_1406B0970
{
    int nX;                     // 0x00
    int nY;                     // 0x04

    Point_1406B0970(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct Rect_1406B0970
{
    int nLeft;                  // 0x00
    int nTop;                   // 0x04
    int nWidth;                 // 0x08
    int nHeight;                // 0x0C
};

class Layout_1406B0970
{
public:
    char pad000[0xE0];          // 0x000
    int nOrientation;           // 0x0E0
    char pad0E4[0x104];         // 0x0E4
    Rect_1406B0970* pRects;     // 0x1E8

    Point_1406B0970 sub_00000001406B0970(int nIndex);
};

// Returns the point just past the previous rectangle along the layout direction.
// 0x00000001406B0970
Point_1406B0970 Layout_1406B0970::sub_00000001406B0970(int nIndex)
{
    const Rect_1406B0970* pNext = pRects + nIndex;
    const Rect_1406B0970& tRect = pNext[-1];
    return nOrientation == 2 ? Point_1406B0970(tRect.nLeft, tRect.nHeight + tRect.nTop) : Point_1406B0970(tRect.nWidth + tRect.nLeft, tRect.nTop);
}
