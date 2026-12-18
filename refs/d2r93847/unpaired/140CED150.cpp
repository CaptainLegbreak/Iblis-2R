// 0x0000000140CED150  the size of a float rectangle, handed to 0x140CED190
// D2R-only: width and height (right - left, bottom - top) as a two-float vector, passed by reference with the float argument passed on.

struct D2Vector2140CED150
{
    float fX;                                          // +0x00
    float fY;                                          // +0x04

    D2Vector2140CED150(float fNewX, float fNewY) : fX(fNewX), fY(fNewY) {}
};

struct D2Rect140CED150
{
    float fLeft;                                       // +0x00
    float fTop;                                        // +0x04
    float fRight;                                      // +0x08
    float fBottom;                                     // +0x0C
};

void sub_0000000140CED190(const D2Vector2140CED150& tSize, float fValue);   // 0x0000000140CED190

// 0x0000000140CED150
void sub_0000000140CED150(const D2Rect140CED150* pRect, float fValue)
{
    sub_0000000140CED190(D2Vector2140CED150(pRect->fRight - pRect->fLeft, pRect->fBottom - pRect->fTop), fValue);
}
