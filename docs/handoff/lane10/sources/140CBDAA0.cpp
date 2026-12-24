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
// 0x00000001405F8000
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
// The widget's rectangle, inlined here (0x1405F8000).
inline D2UIRectStrc GetRect_140C428C0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }
    return pWidget->tRect;
}

struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_0000000140C37AF0();   // 0x0000000140C37AF0

struct TypeInfo_140C428C0
{
    char pad0[0x10];
    TypeInfo_140C428C0* pBase;              // 0x10
};
struct Widget_140C428C0
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50();
    virtual TypeInfo_140C428C0* GetType();  // 0x58

    bool IsA(const void* pType)
    {
        for (TypeInfo_140C428C0* p = GetType(); p; p = p->pBase)
            if (p == pType)
                return true;
        return false;
    }
};
struct Panel_140C428C0 : Widget_140C428C0
{
    char pad08[0x868 - 0x8];
    D2UIWidgetStrc* pFirst;                 // 0x868
    char pad870[8];
    D2UIWidgetStrc* pSecond;                // 0x878
    char pad880[8];
    D2UIWidgetStrc* pThird;                 // 0x888
};
inline Panel_140C428C0* Cast_140C428C0(Widget_140C428C0* pWidget)
{
    return pWidget && pWidget->IsA(sub_0000000140C37AF0()) ? (Panel_140C428C0*)pWidget : nullptr;
}

struct Root_140C428C0
{
    char pad00[0xD0];
    Widget_140C428C0* pPanel;               // 0xD0
};
struct Unit_140C428C0
{
    char pad00[0x1DC];
    int nSlot;                              // 0x1DC
};
struct Screen_140C428C0
{
    char pad00[0x1A8];
    Root_140C428C0* pRoot;                  // 0x1A8

    D2UIRectStrc GetSlotRect(const Unit_140C428C0* pUnit);
};

// 0x0000000140C428C0
D2UIRectStrc Screen_140C428C0::GetSlotRect(const Unit_140C428C0* pUnit)
{
    if (!pRoot)
        return D2UIRectStrc(0, 0, 0, 0);
    D2UIWidgetStrc* pWidget = nullptr;
    switch (pUnit->nSlot)
    {
    case 0:
        if (Panel_140C428C0* pPanel = Cast_140C428C0(pRoot->pPanel))
            pWidget = pPanel->pThird;
        break;
    case 1:
        if (Panel_140C428C0* pPanel = Cast_140C428C0(pRoot->pPanel))
            pWidget = pPanel->pFirst;
        break;
    case 2:
        if (Panel_140C428C0* pPanel = Cast_140C428C0(pRoot->pPanel))
            pWidget = pPanel->pSecond;
        break;
    }
    if (!pWidget)
        return D2UIRectStrc(0, 0, 0, 0);
    return GetRect_140C428C0(pWidget);
}
