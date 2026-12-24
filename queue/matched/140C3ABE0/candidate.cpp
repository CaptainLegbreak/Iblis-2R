struct EnumType_0000000140122310
{
    void* pVtbl;
    void* p08;
    EnumType_0000000140122310* pBase;       // 0x10
};
EnumType_0000000140122310* sub_00000001405FC540();   // 0x00000001405FC540
EnumType_0000000140122310* sub_0000000140C7FC70();   // 0x0000000140C7FC70

struct D2UIPointStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                // 0x00
    D2UIPointStrc tSize;                    // 0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};

struct Slot_140C3ABE0
{
    char aUnk00[8];
    unsigned char nKind;                    // 0x08
};
struct Slots_140C3ABE0
{
    char aUnk00[0x40];
    Slot_140C3ABE0** ppData;                 // 0x40
    unsigned long long nCount;              // 0x48
};

struct D2UIWidgetStrc
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual EnumType_0000000140122310* GetType();
    char aUnk08[0x30 - 8];
    D2UIWidgetStrc* pParent;                // 0x30
    char aUnk38[0x1A];
    bool bFitToParent;                      // 0x52
    char aUnk53[0x1D];
    D2UIRectStrc tRect;                     // 0x70
    char aUnk80[0xD0 - 0x80];
    D2UIWidgetStrc* pItem;                  // 0xD0
    char aUnkD8[0x200 - 0xD8];
    Slots_140C3ABE0* pSlots;                 // 0x200
    char aUnk208[0x830 - 0x208];
    D2UIWidgetStrc* pFirst;                 // 0x830
    D2UIWidgetStrc* pSecond;                // 0x838
    D2UIWidgetStrc* pThird;                 // 0x840

    __forceinline D2UIWidgetStrc* GetChild(unsigned char nKind) const
    {
        switch (nKind)
        {
        case 0: return pFirst;
        case 1: return pSecond;
        case 2:
        case 3: return pThird;
        default: return nullptr;
        }
    }
    D2UIRectStrc GetRect() const;           // 0x00000001405F8000

    __forceinline D2UIRectStrc GetRectInline() const
    {
        if (bFitToParent)
        {
            const D2UIRectStrc tParentRect = pParent->GetRect();
            return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
        }
        return tRect;
    }
};

struct Widget;
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x00000001405F7CC0

template<EnumType_0000000140122310* (*pfnType)()> __forceinline D2UIWidgetStrc* Cast_140C3ABE0(D2UIWidgetStrc* pWidget)
{
    if (pWidget)
    {
        EnumType_0000000140122310* pWanted = pfnType();
        for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}

struct Index_140C3ABE0
{
    unsigned int nValue;
};

struct Panel_140C3ABE0
{
    void* pVtbl;
    D2UIWidgetStrc* pWidget;                // 0x08

    D2UIRectStrc sub_0000000140C3ABE0(const Index_140C3ABE0& tIndex) const;
};

// The rectangle of the image inside the child widget that shows the indexed slot, or an empty one.
// 0x0000000140C3ABE0
D2UIRectStrc Panel_140C3ABE0::sub_0000000140C3ABE0(const Index_140C3ABE0& tIndex) const
{
    const unsigned int nIndex = tIndex.nValue;
    D2UIWidgetStrc* pOwner = pWidget;
    D2UIWidgetStrc* pItem = Cast_140C3ABE0<sub_0000000140C7FC70>(pOwner->pItem);
    Slots_140C3ABE0* pSlots = pOwner->pSlots;
    if (pSlots && pItem)
    {
        const unsigned short nSlot = (unsigned short)nIndex;
        if (nSlot < pSlots->nCount)
        {
            if (Slot_140C3ABE0* pSlot = pSlots->ppData[nSlot])
            {
                D2UIWidgetStrc* pChild = pItem->GetChild(pSlot->nKind);
                if (D2UIWidgetStrc* pImage = Cast_140C3ABE0<sub_00000001405FC540>((D2UIWidgetStrc*)UI_FindDescendantByName((Widget*)pChild, "Image")))
                    return pImage->GetRectInline();
            }
        }
    }
    return D2UIRectStrc(0, 0, 0, 0);
}
