// Lays out a scroll bar: the first arrow sits just before the bar (left of it when horizontal, above it otherwise),
// the second arrow after it, the track takes the bar's size, and the track is then refreshed.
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

__forceinline D2UIRectStrc RectOf_140688F30(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }
    return pWidget->tRect;
}

void sub_00000001406B5CA0(D2UIWidgetStrc* pTrack);   // 0x00000001406B5CA0

struct ScrollBar_140688F30 : D2UIWidgetStrc
{
    char _unk0x80[0x5C8 - 0x80];
    bool bHorizontal;                                  // +0x5C8
    char _unk0x5C9[0x658 - 0x5C9];
    D2UIWidgetStrc* pFirstArrow;                       // +0x658
    D2UIWidgetStrc* pSecondArrow;                      // +0x660
    char _unk0x668[0x690 - 0x668];
    D2UIWidgetStrc* pTrack;                            // +0x690

    void Layout();
};

// 0x0000000140688F30
void ScrollBar_140688F30::Layout()
{
    D2UIWidgetStrc* pFirst = pFirstArrow;
    if (bHorizontal)
        pFirst->tRect.tPosition = D2UIPointStrc(-RectOf_140688F30(pFirst).tSize.nX, 0);
    else
        pFirst->tRect.tPosition = D2UIPointStrc(0, -RectOf_140688F30(pFirst).tSize.nY);
    const D2UIRectStrc tSelf = RectOf_140688F30(this);
    D2UIWidgetStrc* pSecond = pSecondArrow;
    if (bHorizontal)
        pSecond->tRect.tPosition = D2UIPointStrc(RectOf_140688F30(pSecond).tSize.nX, 0);
    else
        pSecond->tRect.tPosition = D2UIPointStrc(0, tSelf.tSize.nY);
    pTrack->tRect.tSize = tSelf.tSize;
    sub_00000001406B5CA0(pTrack);
}
