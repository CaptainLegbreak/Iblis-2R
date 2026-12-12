struct D2RectStrc
{
    float fLeft;                            // 0x00
    float fTop;                             // 0x04
    float fRight;                           // 0x08
    float fBottom;                          // 0x0C
};

struct D2SizeStrc
{
    float fWidth;                           // 0x00
    float fHeight;                          // 0x04
};

// The rectangle's width and height.
// 0x00000001410CEDC0
D2SizeStrc* sub_00000001410CEDC0(const D2RectStrc* pRect, D2SizeStrc* pSize)
{
    pSize->fWidth = pRect->fRight - pRect->fLeft;
    pSize->fHeight = pRect->fBottom - pRect->fTop;
    return pSize;
}
