namespace
{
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

    D2UIRectStrc GetRect() const;
    D2UIRectStrc GetChildrenRect() const;   // 0x0000000140667990
};

// The verified rectangle getter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG
// did: a fitToParent widget has its parent's size at the origin, any other one its own position and size.
// 0x0000000140667940
__declspec(noinline) D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}
}


// GetRect, as LTCG inlined it into its callers one level deep.
inline D2UIRectStrc GetRectInlined_1406B24F0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}


struct ScrollView_1406B24F0 : D2UIWidgetStrc
{
    char _unk0x80[0x90 - 0x80];
    D2UIWidgetStrc* pContent;                          // +0x90
};

// Whether the content fits the view's height.
// 0x00000001406B24F0
bool sub_00000001406B24F0(ScrollView_1406B24F0* pView)
{
    bool bFits = false;
    const D2UIRectStrc tContent = pView->pContent->GetChildrenRect();
    const D2UIPointStrc tViewSize = GetRectInlined_1406B24F0(pView).tSize;
    if (tContent.tSize.nY <= tViewSize.nY)
        bFits = true;
    return bFits;
}
