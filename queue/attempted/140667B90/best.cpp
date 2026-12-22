struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                           // +0x00
    D2UIPointStrc tSize;                               // +0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};

struct sub_0000000140189160_Node;
float sub_0000000140189160(sub_0000000140189160_Node* pNode);   // 0x0000000140189160

struct D2UIWidgetStrc;
struct Point { int x, y; };
Point* PositionPhysical_140D096B0(D2UIWidgetStrc*, Point*); // 0x0000000140667CC0

struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    D2UIRectStrc tMargin;                              // +0x38
    char _unk0x48[0x0A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70
    float fScale;                                      // +0x80

    D2UIRectStrc GetRect() const;   // 0x0000000140667940
    bool Contains(D2UIPointStrc tPoint);
};

inline D2UIRectStrc GetRect_140667B90(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }
    return pWidget->tRect;
}

// Whether a screen point falls inside the widget's rectangle grown by its margins, scaled by the parent's scale and
// the widget's own, at its on-screen position.
// 0x0000000140667B90
bool D2UIWidgetStrc::Contains(D2UIPointStrc tPoint)
{
    const D2UIRectStrc tRectNow = GetRect_140667B90(this);
    const int nLeft = -tMargin.tPosition.nX;
    const int nTop = -tMargin.tPosition.nY;
    const int nWidth = tMargin.tPosition.nX + tMargin.tSize.nX + tRectNow.tSize.nX;
    const int nHeight = tMargin.tPosition.nY + tMargin.tSize.nY + tRectNow.tSize.nY;
    float fTotal = pParent ? sub_0000000140189160((sub_0000000140189160_Node*)pParent) : 1.0f;
    fTotal *= fScale;
    const int nX0 = (int)((float)nLeft * fTotal);
    const int nY0 = (int)((float)nTop * fTotal);
    const int nW = (int)((float)nWidth * fTotal);
    const int nH = (int)((float)nHeight * fTotal);
    Point tPosition;
    const Point* pPosition = PositionPhysical_140D096B0(this, &tPosition);
    const int nX = pPosition->x + nX0;
    const int nY = pPosition->y + nY0;
    return tPoint.nX >= nX && tPoint.nY >= nY && tPoint.nX < nX + nW && tPoint.nY < nY + nH;
}
