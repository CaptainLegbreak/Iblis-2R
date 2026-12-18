// The window's size: width and height of the D2R window's rectangle. Written from the disassembly.

struct D2RWindowRectStrc
{
    D2RWindowRectStrc() : nX(0), nY(0), nWidth(0), nHeight(0) {}
    int nX;
    int nY;
    int nWidth;
    int nHeight;
};

struct D2RWindowSizeStrc
{
    int nWidth;
    int nHeight;
};

struct D2RWindowStrc
{
    D2RWindowRectStrc GetRect();   // 0x0000000141207B20
};

D2RWindowStrc* sub_0000000140901770();   // 0x0000000140901770

// 0x00000001406545D0
D2RWindowSizeStrc sub_00000001406545D0()
{
    D2RWindowStrc* pWindow = sub_0000000140901770();
    const D2RWindowRectStrc tRect = pWindow->GetRect();
    D2RWindowSizeStrc tSize;
    tSize.nWidth = tRect.nWidth;
    tSize.nHeight = tRect.nHeight;
    return tSize;
}
