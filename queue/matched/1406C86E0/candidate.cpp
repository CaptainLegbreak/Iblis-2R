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
    char _unk0x53[0x05];
    D2UIWidgetStrc** ppChildren;                       // +0x58
    unsigned long long nChildren;                      // +0x60
    unsigned long long nChildRoom;                     // +0x68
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
inline D2UIRectStrc GetRectInlined_1406C86E0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

// GetRect for a widget whose fitToParent flag has been read already.
inline D2UIRectStrc GetRect_1406C86E0(const D2UIWidgetStrc* pWidget, bool bFitToParent)
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

// Moves the widget along x and keeps its y.
inline void SetPositionX_1406C86E0(D2UIWidgetStrc* pWidget, bool bFitToParent, int nX)
{
    const int nY = GetRect_1406C86E0(pWidget, bFitToParent).tPosition.nY;
    pWidget->tRect.tPosition.nX = nX;
    pWidget->tRect.tPosition.nY = nY;
}

struct Shown_1406C86E0
{
    char _unk0x00[0x51];
    bool bShown;                                       // +0x51
};

struct Flow_1406C86E0 : D2UIWidgetStrc
{
    char _unk0x80[0x08];
    int nSpacing;                                      // +0x88
    int nDirection;                                    // +0x8C

    void PlaceChildrenInRow();
};

// Puts the children that show next to each other, to the right or to the left.
// 0x00000001406C86E0
void Flow_1406C86E0::PlaceChildrenInRow()
{
    D2UIWidgetStrc* pLast = nullptr;
    D2UIWidgetStrc** const ppEnd = ppChildren + nChildren;
    for (D2UIWidgetStrc** ppChild = ppChildren; ppChild != ppEnd; ++ppChild)
    {
        D2UIWidgetStrc* const pChild = *ppChild;
        if (!reinterpret_cast<const Shown_1406C86E0*>(pChild)->bShown)
            continue;
        const int nSide = nDirection;
        if (!pLast)
        {
            const bool bFits = pChild->bFitToParent;
            int nX;
            if (nSide == 0)
                nX = 0;
            else
                nX = -GetRect_1406C86E0(pChild, bFits).tSize.nX;
            SetPositionX_1406C86E0(pChild, bFits, nX);
        }
        else
        {
            bool bFits;
            int nX;
            if (nSide == 0)
            {
                const D2UIRectStrc tLast = GetRectInlined_1406C86E0(pLast);
                nX = tLast.tPosition.nX + tLast.tSize.nX + nSpacing;
                bFits = pChild->bFitToParent;
            }
            else
            {
                bFits = pChild->bFitToParent;
                const int nWidth = GetRect_1406C86E0(pChild, bFits).tSize.nX;
                nX = GetRectInlined_1406C86E0(pLast).tPosition.nX - nSpacing - nWidth;
            }
            SetPositionX_1406C86E0(pChild, bFits, nX);
        }
        pLast = *ppChild;
    }
}
