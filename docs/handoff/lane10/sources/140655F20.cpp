#include <math.h>

struct Size_1405E9A20
{
    int nWidth;                                        // +0x00
    int nHeight;                                       // +0x04
};
Size_1405E9A20 sub_0000000140655D10();   // 0x0000000140655D10

struct Point_140655F20
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    Point_140655F20() = default;
    Point_140655F20(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct Rect_140655F20
{
    Point_140655F20 tPosition;                         // +0x00
    Point_140655F20 tSize;                             // +0x08

    Rect_140655F20() = default;
    Rect_140655F20(const Point_140655F20& tAt, const Point_140655F20& tNew) : tPosition(tAt), tSize(tNew) {}
};

struct Point
{
    int x;
    int y;
};

inline Point Scale_140655F20(int nWidth, int nHeight, float fScale)
{
    Point tScaled;
    tScaled.x = static_cast<int>(floorf(static_cast<float>(nWidth) * fScale));
    tScaled.y = static_cast<int>(floorf(static_cast<float>(nHeight) * fScale));
    return tScaled;
}

// The middle of the window's layout, at this share of its size.
// 0x0000000140655F20
Rect_140655F20 sub_0000000140655F20(float fShare)
{
    const Size_1405E9A20 tFull = sub_0000000140655D10();
    const int nWidth = tFull.nWidth;
    const int nHeight = tFull.nHeight;
    const Point tSize = Scale_140655F20(nWidth, nHeight, fShare);
    const Point tKept = tSize;
    const int nX = (nWidth - tSize.x) / 2;
    const int nY = (nHeight - tSize.y) / 2;
    Rect_140655F20 tRect;
    tRect.tPosition.nX = nX;
    tRect.tPosition.nY = nY;
    tRect.tSize.nX = tKept.x;
    tRect.tSize.nY = tKept.y;
    return tRect;
}
