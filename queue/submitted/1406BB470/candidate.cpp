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
inline D2UIRectStrc GetRectInlined_1406BB470(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

struct WidgetType
{
    char _unk0x00[0x10];
    const WidgetType* parent;                          // +0x10
};
WidgetType* sub_00000001406BAA70();   // 0x00000001406BAA70

// The same widget, by its virtual functions.
struct Node_1406BB470
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetOpen(bool bOpen);                  // +0x48
    virtual void SetShown(bool bShown);                // +0x50
    virtual const WidgetType* GetType();               // +0x58
    char _unk0x08[0x49];
    bool bOpen;                                        // +0x51
};

// The widget itself when it is of the wanted type, else nothing.
inline D2UIWidgetStrc* AsNode_1406BB470(D2UIWidgetStrc* pWidget)
{
    if (pWidget)
    {
        const WidgetType* const pWanted = sub_00000001406BAA70();
        for (const WidgetType* pType = reinterpret_cast<Node_1406BB470*>(pWidget)->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}

// The widget's height: the solved function, kept in this unit for its register knowledge.
// 0x0000000140657860
static __declspec(noinline) int sub_0000000140657860(const D2UIWidgetStrc* pWidget)
{
    return GetRectInlined_1406BB470(pWidget).tSize.nY;
}

struct List_1406BB470 : D2UIWidgetStrc
{
    D2UIWidgetStrc* GetChild(int nChild) const
    {
        return nChild >= 0 && static_cast<unsigned int>(nChild) < nChildren ? ppChildren[nChild] : nullptr;
    }
    void SetOpen(int nChild, bool bOpen);
};

// Opens or closes one entry of the list, and moves the entries under it by its height.
// 0x00000001406BB470
void List_1406BB470::SetOpen(int nChild, bool bOpen)
{
    D2UIWidgetStrc* const pChild = AsNode_1406BB470(GetChild(nChild));
    if (!pChild)
        return;
    if (reinterpret_cast<Node_1406BB470*>(pChild)->bOpen == bOpen)
        return;
    reinterpret_cast<Node_1406BB470*>(pChild)->SetOpen(bOpen);
    reinterpret_cast<Node_1406BB470*>(pChild)->SetShown(bOpen);
    for (int nNext = nChild + 1; static_cast<unsigned long long>(nNext) < nChildren; ++nNext)
    {
        D2UIWidgetStrc* const pNext = AsNode_1406BB470(GetChild(nNext));
        if (pNext)
        {
            const int nMove = sub_0000000140657860(pChild) * (bOpen ? 1 : -1);
            pNext->tRect.tPosition.nY = GetRectInlined_1406BB470(pNext).tPosition.nY + nMove;
            tRect.tSize.nY = sub_0000000140657860(this) + nMove;
        }
    }
}
