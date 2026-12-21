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

// GetRect, as LTCG inlined it into its callers one level deep.
inline D2UIRectStrc GetRectInlined_1406AFFA0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Splitter_1406AFFA0 : D2UIWidgetStrc
{
    char _unk0x80[0xD8 - 0x80];
    D2UIWidgetStrc* pOther;                            // +0xD8
    int nOrientation;                                  // +0xE0
};

namespace
{
// The verified size difference, kept in this unit for its register knowledge, as LTCG had.
// Returns how much larger the widget is than its linked widget, in height for orientation 2 and in width otherwise.
// 0x00000001406AFFA0
__declspec(noinline) int sub_00000001406AFFA0(Splitter_1406AFFA0* pWidget)
{
    if (pWidget->nOrientation == 2)
    {
        int nHeight = GetRectInlined_1406AFFA0(pWidget).tSize.nY;
        return nHeight - GetRectInlined_1406AFFA0(pWidget->pOther).tSize.nY;
    }
    return GetRectInlined_1406AFFA0(pWidget).tSize.nX - GetRectInlined_1406AFFA0(pWidget->pOther).tSize.nX;
}
}

extern "C" float __cdecl fabsf(float);
#pragma intrinsic(fabsf)

// The widget's own rectangle without asking the parent: a fitToParent widget sits at the origin.
inline D2UIRectStrc GetOwnRect_1406B1C80(const D2UIWidgetStrc* pWidget)
{
    D2UIRectStrc tRect;
    if (pWidget->bFitToParent)
    {
        tRect.tPosition.nX = 0;
        tRect.tPosition.nY = 0;
        tRect.tSize.nX = 0;
        tRect.tSize.nY = 0;
    }
    else
        tRect = pWidget->tRect;
    return tRect;
}

// The linked widget's offset (its y in orientation 2, else its x) as a positive fraction of the size difference.
// 0x00000001406B1C80
float sub_00000001406B1C80(Splitter_1406AFFA0* pWidget)
{
    const D2UIWidgetStrc* pOther = pWidget->pOther;
    int nValue;
    if (pWidget->nOrientation == 2)
        nValue = GetOwnRect_1406B1C80(pOther).tPosition.nY;
    else
        nValue = pOther->bFitToParent ? 0 : pOther->tRect.tPosition.nX;
    float fValue = (float)nValue;
    return fabsf(fValue / (float)sub_00000001406AFFA0(pWidget));
}
