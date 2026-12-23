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
inline D2UIRectStrc GetRectInlined_140D50460(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

// GetRect where only the position is wanted: a widget that fits its parent is at the origin.
inline D2UIRectStrc GetPlace_140D50460(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
        return D2UIRectStrc(0, 0, 0, 0);
    return pWidget->tRect;
}

struct Drawn_140D50460
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Draw();                               // +0x18
    char _unk0x08[0x49];
    bool bShown;                                       // +0x51
};

struct Scroll_140D50460 : D2UIWidgetStrc
{
    char _unk0x80[0x78];
    D2UIWidgetStrc tContent;                           // +0xF8

    void Draw();
};

// The first entry that reaches down to nTop; the entries are in order from top to bottom.
inline D2UIWidgetStrc** FindFirst_140D50460(D2UIWidgetStrc** ppFirst, D2UIWidgetStrc** ppLast, int nTop)
{
    while (ppFirst != ppLast)
    {
        D2UIWidgetStrc** const ppMiddle = ppFirst + (ppLast - ppFirst) / 2;
        const D2UIRectStrc tEntry = GetRectInlined_140D50460(*ppMiddle);
        if (tEntry.tPosition.nY + tEntry.tSize.nY < nTop)
            ppFirst = ppMiddle + 1;
        else
            ppLast = ppMiddle;
    }
    return ppFirst;
}

// Draws the entries of the content that are in view, then the widget's own children.
// 0x0000000140D50460
void Scroll_140D50460::Draw()
{
    const int nTop = -GetPlace_140D50460(&tContent).tPosition.nY;
    const int nBottom = nTop + GetRectInlined_140D50460(this).tSize.nY;
    D2UIWidgetStrc** const ppEntryEnd = tContent.ppChildren + tContent.nChildren;
    for (D2UIWidgetStrc** ppEntry = FindFirst_140D50460(tContent.ppChildren, ppEntryEnd, nTop); ppEntry != ppEntryEnd; ++ppEntry)
    {
        D2UIWidgetStrc* const pEntry = *ppEntry;
        if (GetRectInlined_140D50460(pEntry).tPosition.nY > nBottom)
            break;
        reinterpret_cast<Drawn_140D50460*>(pEntry)->Draw();
    }
    if (reinterpret_cast<Drawn_140D50460*>(this)->bShown)
    {
        D2UIWidgetStrc** const ppEnd = ppChildren + nChildren;
        for (D2UIWidgetStrc** ppChild = ppChildren; ppChild != ppEnd; ++ppChild)
        {
            if (reinterpret_cast<Drawn_140D50460*>(*ppChild)->bShown)
                reinterpret_cast<Drawn_140D50460*>(*ppChild)->Draw();
        }
    }
}
