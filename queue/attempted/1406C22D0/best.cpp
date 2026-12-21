struct D2UIRectStrc
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;
};

struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                // 0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                      // 0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                     // 0x70

    D2UIRectStrc GetRect() const; // 0x0000000140667940
};
D2UIWidgetStrc* sub_0000000140667600(D2UIWidgetStrc* pRoot, const char* szName);   // 0x0000000140667600

// The inlined D2UIWidgetStrc::GetRect: a widget that fits its parent takes the parent's size at the origin.
inline D2UIRectStrc GetWidgetRect_1406C22D0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        D2UIRectStrc tParent = pWidget->pParent->GetRect();
        D2UIRectStrc tRect;
        tRect.nX = 0;
        tRect.nY = 0;
        tRect.nWidth = tParent.nWidth;
        tRect.nHeight = tParent.nHeight;
        return tRect;
    }
    return pWidget->tRect;
}

struct Slot_1406C22D0
{
    int nKind;                              // 0x00
    char unk0x04[0x0C];
};

struct Panel_1406C22D0
{
    char unk0x000[0xD0];
    D2UIWidgetStrc* pRoot;                  // 0x0D0
    char unk0x0D8[0x290 - 0x0D8];
    Slot_1406C22D0* pSlots;                 // 0x290
    int nSlots;                             // 0x298
};

class Owner_1406C22D0
{
public:
    D2UIRectStrc GetSlotRect(const int& nSlot);

    void* pVtbl;                            // 0x00
    Panel_1406C22D0* pPanel;                // 0x08
};

// Returns the rectangle of the slot's widget ("Image" for kind 1, "ListToggle" for kind 0), or an empty rectangle.
// 0x00000001406C22D0
D2UIRectStrc Owner_1406C22D0::GetSlotRect(const int& nSlot)
{
    Panel_1406C22D0* pPanel = this->pPanel;
    int i = nSlot;
    if (i >= 0 && i < pPanel->nSlots && pPanel->pRoot)
    {
        int nKind = pPanel->pSlots[i].nKind;
        const char* szName;
        if (nKind == 1)
            szName = "Image";
        else if (nKind == 0)
            szName = "ListToggle";
        else
            szName = nullptr;
        if (szName)
        {
            if (D2UIWidgetStrc* pWidget = sub_0000000140667600(pPanel->pRoot, szName))
                return GetWidgetRect_1406C22D0(pWidget);
        }
    }
    D2UIRectStrc tEmpty;
    tEmpty.nX = 0;
    tEmpty.nY = 0;
    tEmpty.nWidth = 0;
    tEmpty.nHeight = 0;
    return tEmpty;
}
