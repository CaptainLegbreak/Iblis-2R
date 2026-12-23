// 0x00000001406C71A0

struct Color_1406754C0
{
    float r, g, b, a;
};

namespace {

struct D2UIPointStrc
{
    int nX;
    int nY;
    D2UIPointStrc() = default;
    D2UIPointStrc(int x, int y) : nX(x), nY(y) {}
};

struct D2UIRectStrc
{
    D2UIPointStrc tPosition;
    D2UIPointStrc tSize;
    D2UIRectStrc() = default;
    D2UIRectStrc(int x, int y, int w, int h) : tPosition(x, y), tSize(w, h) {}
};

struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;            // +0x30
    char _unk0x38[0x19];
    bool bVisible;                      // +0x51
    bool bFitToParent;                  // +0x52
    char _unk0x53[5];
    D2UIWidgetStrc** ppChildren;        // +0x58
    unsigned long long nChildren;       // +0x60
    char _unk0x68[8];
    D2UIRectStrc tRect;                 // +0x70
    float fScale;                       // +0x80
    char _unk0x84[4];
    Color_1406754C0 color88;            // +0x88
    Color_1406754C0 color98;            // +0x98
    char _unk0xA8[8];
    void* pB0;                          // +0xB0
    D2UIPointStrc sub_00000001401891A0() const;   // 0x00000001401891A0
};

struct Vtbl
{
    void* f0;
    void* f8;
    void* f10;
    void (*f18)(void*);
};

struct TailObj
{
    virtual void s0() {}
    virtual void s1() {}
    virtual void s2() {}
    virtual void s3() {}
};

} // namespace

struct Point { int x, y; };
struct Widget;
Point* PositionPhysical_140D096B0(Widget* pWidget, Point* pOut);   // 0x0000000140667CC0
void sub_00000001405276D0(int nX, int nY, int nWidth, int nHeight, const Color_1406754C0* pColor);   // 0x00000001405276D0

// 0x00000001406C71A0
void sub_00000001406C71A0(D2UIWidgetStrc* pWidget)
{
    {
        D2UIPointStrc tSize;
        Point tPosHome;
        Point tPos = *PositionPhysical_140D096B0(reinterpret_cast<Widget*>(pWidget), &tPosHome);
        tSize = pWidget->sub_00000001401891A0();
        int nLeft = tPos.x;
        int nTop = tPos.y;
        int nBottom = tPos.y + tSize.nY;
        int nRight = tPos.x + tSize.nX;
        sub_00000001405276D0(nLeft, nTop, nRight, nBottom, &pWidget->color88);
        sub_00000001405276D0(nLeft, nTop, nRight, nTop + 1, &pWidget->color98);
        sub_00000001405276D0(nLeft, nTop, nLeft + 1, nBottom, &pWidget->color98);
        sub_00000001405276D0(nLeft, nBottom - 1, nRight, nBottom, &pWidget->color98);
        sub_00000001405276D0(nRight - 1, nTop, nRight, nBottom, &pWidget->color98);
    }
    if (pWidget->bVisible)
    {
        D2UIWidgetStrc** ppChild = pWidget->ppChildren;
        D2UIWidgetStrc** ppEnd = ppChild + pWidget->nChildren;
        while (ppChild != ppEnd)
        {
            D2UIWidgetStrc* pChild = *ppChild;
            if (pChild->bVisible)
                (*reinterpret_cast<Vtbl**>(pChild))->f18(pChild);
            ++ppChild;
        }
    }
    reinterpret_cast<TailObj*>(&pWidget->pB0)->s3();
}
