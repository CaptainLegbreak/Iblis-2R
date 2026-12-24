#include <math.h>

struct Size_14057AE80
{
    int nWidth;                                        // +0x00
    int nHeight;                                       // +0x04
};
Size_14057AE80 sub_00000001405E63E0();   // 0x00000001405E63E0

struct Point_1405E65F0
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    Point_1405E65F0() = default;
    Point_1405E65F0(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct Rect_1405E65F0
{
    Point_1405E65F0 tPosition;                         // +0x00
    Point_1405E65F0 tSize;                             // +0x08

    Rect_1405E65F0() = default;
    Rect_1405E65F0(const Point_1405E65F0& tAt, const Point_1405E65F0& tNew) : tPosition(tAt), tSize(tNew) {}
};

struct Point
{
    int x;
    int y;
};

inline Point Scale_1405E65F0(int nWidth, int nHeight, float fScale)
{
    Point tScaled;
    tScaled.x = static_cast<int>(floorf(static_cast<float>(nWidth) * fScale));
    tScaled.y = static_cast<int>(floorf(static_cast<float>(nHeight) * fScale));
    return tScaled;
}

// The middle of the window's layout, at this share of its size.
// 0x00000001405E65F0
Rect_1405E65F0 sub_00000001405E65F0(float fShare)
{
    const Size_14057AE80 tFull = sub_00000001405E63E0();
    const int nWidth = tFull.nWidth;
    const int nHeight = tFull.nHeight;
    const Point tSize = Scale_1405E65F0(nWidth, nHeight, fShare);
    const Point tKept = tSize;
    const int nX = (nWidth - tSize.x) / 2;
    const int nY = (nHeight - tSize.y) / 2;
    Rect_1405E65F0 tRect;
    tRect.tPosition.nX = nX;
    tRect.tPosition.nY = nY;
    tRect.tSize.nX = tKept.x;
    tRect.tSize.nY = tKept.y;
    return tRect;
}
