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
inline D2UIRectStrc GetRectInlined_140D500D0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Scaled_140D500D0 : D2UIWidgetStrc
{
    float fScale;                                      // +0x80
    char _unk0x84[0x74];
    D2UIWidgetStrc tChild;                             // +0xF8

    void FitToParent();
};

// GetRect where only the size is wanted: a widget that fits its parent has the parent's.
inline D2UIRectStrc GetSizeRect_140D500D0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
        return pWidget->pParent->GetRect();
    return pWidget->tRect;
}

// Gives the widget its parent's size over its own scale, and centers the child in it.
// 0x0000000140D500D0
void Scaled_140D500D0::FitToParent()
{
    const D2UIWidgetStrc* const pOuter = pParent;
    if (!pOuter)
        return;
    const float fOwnScale = fScale;
    const D2UIPointStrc tParentSize = GetRectInlined_140D500D0(pOuter).tSize;
    tRect.tSize.nX = static_cast<int>(static_cast<float>(tParentSize.nX) / fOwnScale);
    tRect.tSize.nY = static_cast<int>(static_cast<float>(tParentSize.nY) / fOwnScale);
    const int nWidth = (bFitToParent ? pOuter->GetRect() : tRect).tSize.nX;
    const int nChildWidth = GetSizeRect_140D500D0(&tChild).tSize.nX;
    tChild.tRect.tPosition.nX = (nWidth - nChildWidth) / 2;
}
