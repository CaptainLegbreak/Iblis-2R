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
inline D2UIRectStrc GetRectInlined_1406C22D0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct Widget {
    void* virtualTable;
    const char* name;
    unsigned char reserved[72];
    Widget** begin;
    unsigned long long count;
};

// The verified search, kept in this unit for its register knowledge.
// 0x0000000140667600
static __declspec(noinline) Widget* UI_FindDescendantByName(Widget* root, const char* name)
{
    Widget** end = root->begin + root->count;
    for (Widget** it = root->begin; it != end; ++it) {
        Widget* child = *it;
        const char* left = child->name;
        const char* right = name;
        unsigned int a = static_cast<unsigned char>(*left++);
        unsigned int b = static_cast<unsigned char>(*right++);
        while (a) {
            if (a != b)
                goto searchChildren;
            a = static_cast<unsigned char>(*left++);
            b = static_cast<unsigned char>(*right++);
        }
        if (a == b)
            return child;
    searchChildren:
        Widget* match = UI_FindDescendantByName(child, name);
        if (match)
            return match;
    }
    return nullptr;
}

struct Slot_1406C22D0
{
    int nKind;                                         // +0x00
    int aMore[3];                                      // +0x04
};

struct Panel_1406C22D0
{
    char _unk0x000[0xD0];
    Widget* pRoot;                                     // +0x0D0
    char _unk0x0D8[0x290 - 0xD8];
    Slot_1406C22D0* pSlots;                            // +0x290
    int nSlots;                                        // +0x298
};

struct Owner_1406C22D0
{
    void* pVtbl;                                       // +0x00
    Panel_1406C22D0* pPanel;                           // +0x08

    D2UIRectStrc GetSlotRect(const int& nSlot) const;
};

// The place of a slot's picture or toggle, or an empty rectangle when there is none.
// 0x00000001406C22D0
D2UIRectStrc Owner_1406C22D0::GetSlotRect(const int& nSlot) const
{
    const Panel_1406C22D0* const pShown = pPanel;
    if (nSlot >= 0 && nSlot < pShown->nSlots && pShown->pRoot)
    {
        const int nKind = pShown->pSlots[nSlot].nKind;
        Widget* pWidget = nullptr;
        if (nKind == 1)
            pWidget = UI_FindDescendantByName(pShown->pRoot, "Image");
        else if (nKind == 0)
            pWidget = UI_FindDescendantByName(pShown->pRoot, "ListToggle");
        if (pWidget)
            return GetRectInlined_1406C22D0(reinterpret_cast<const D2UIWidgetStrc*>(pWidget));
    }
    return D2UIRectStrc(0, 0, 0, 0);
}
