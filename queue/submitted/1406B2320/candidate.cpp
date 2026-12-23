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
inline D2UIRectStrc GetRectInlined_1406B2320(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}


struct Owner_140688E60
{
    char pad000[0x5C8];
    bool bHorizontal;                                  // +0x5C8
};
void sub_0000000140688E60(Owner_140688E60* pThis, bool bActive);   // 0x0000000140688E60

struct Child_1406B2320
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Refresh();                            // +0x10
    char pad08[0x48];
    bool bVisible;                                     // +0x50
};

struct ScrollView_1406B2320 : D2UIWidgetStrc
{
    char _unk0x80[0x90 - 0x80];
    D2UIWidgetStrc* pContent;                          // +0x90
    char _unk0x98[0xC0 - 0x98];
    Owner_140688E60* pScrollBar;                       // +0xC0
};

struct View_1406B2320
{
    char _unk0x00[0x50];
    bool bVisible;                                     // +0x50
    char _unk0x51[0x07];
    Child_1406B2320** ppChildren;                      // +0x58
    unsigned long long nChildren;                      // +0x60
};

// Turns the scroll bar on when the content is larger than the view along its direction, then refreshes the
// visible children of a visible view.
// 0x00000001406B2320
void sub_00000001406B2320(ScrollView_1406B2320* pView)
{
    if (pView->pScrollBar)
    {
        D2UIRectStrc tContent = pView->pContent->GetChildrenRect();
        D2UIRectStrc tRect = GetRectInlined_1406B2320(pView);
        const D2UIPointStrc tViewSize = tRect.tSize;
        bool bNeeded = pView->pScrollBar->bHorizontal ? tContent.tSize.nX > tViewSize.nX : tContent.tSize.nY > tViewSize.nY;
        sub_0000000140688E60(pView->pScrollBar, bNeeded);
    }
    View_1406B2320* pSelf = (View_1406B2320*)pView;
    if (pSelf->bVisible)
    {
        Child_1406B2320** ppEnd = pSelf->ppChildren + pSelf->nChildren;
        for (Child_1406B2320** pp = pSelf->ppChildren; pp != ppEnd; ++pp)
        {
            if ((*pp)->bVisible)
                (*pp)->Refresh();
        }
    }
}
