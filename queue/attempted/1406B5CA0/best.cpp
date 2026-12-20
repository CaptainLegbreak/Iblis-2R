namespace {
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

struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70

    __declspec(noinline) D2UIRectStrc GetRect() const;   // 0x0000000140667940
};

// 0x0000000140667940
D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}

// Call-site copy of GetRect at the original's inline level; the parent recursion calls the real member.
__forceinline D2UIRectStrc InlineRect_1406B5CA0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }
    return pWidget->tRect;
}

struct CenterPanel_1406B5CA0 : D2UIWidgetStrc
{
    char _unk0x80[0x500];
    D2UIWidgetStrc* pChild;                            // +0x580
    bool bVertical;                                    // +0x588
};

}

// Centres the child widget inside the panel, vertically or horizontally, keeping its other coordinate.
// 0x00000001406B5CA0
void sub_00000001406B5CA0(CenterPanel_1406B5CA0* pPanel)
{
    const D2UIRectStrc tRect = InlineRect_1406B5CA0(pPanel);
    D2UIWidgetStrc* pChild = pPanel->pChild;
    if (pPanel->bVertical)
    {
        const D2UIRectStrc tChildRect = InlineRect_1406B5CA0(pChild);
        pChild->tRect.tPosition.nX = tChildRect.tPosition.nX;
        pChild->tRect.tPosition.nY = (tRect.tSize.nY - tChildRect.tSize.nY) / 2;
    }
    else
    {
        const D2UIRectStrc tChildRect = InlineRect_1406B5CA0(pChild);
        pChild->tRect.tPosition.nX = (tRect.tSize.nX - tChildRect.tSize.nX) / 2;
        pChild->tRect.tPosition.nY = tChildRect.tPosition.nY;
    }
}
