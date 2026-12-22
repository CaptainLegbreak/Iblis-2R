struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_0000000140D3F7E0();   // 0x0000000140D3F7E0

struct TypeNode_140D555D0
{
    char pad00[0x10];
    TypeNode_140D555D0* pParent;    // 0x10
};

struct Item_140D555D0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Release();                     // 0x18
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual TypeNode_140D555D0* GetType();      // 0x58
    char pad08[0x550];
    int nState;                                 // 0x558
};

struct Owner_140D555D0
{
    char pad00[0x58];
    Item_140D555D0** ppItems;   // 0x58
    unsigned long long nItems;  // 0x60
};

inline bool IsKindOf_140D555D0(Item_140D555D0* pItem)
{
    if (!pItem)
        return false;
    TypeNode_140D555D0* pWanted = reinterpret_cast<TypeNode_140D555D0*>(sub_0000000140D3F7E0());
    for (TypeNode_140D555D0* pType = pItem->GetType(); pType; pType = pType->pParent)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// 0x0000000140D555D0
void sub_0000000140D555D0(Owner_140D555D0* pThis)
{
    Item_140D555D0* pKept = nullptr;
    Item_140D555D0** ppEnd = pThis->ppItems + pThis->nItems;
    for (Item_140D555D0** ppItem = pThis->ppItems; ppItem != ppEnd; ++ppItem)
    {
        Item_140D555D0*& rItem = *ppItem;
        if (IsKindOf_140D555D0(rItem) && (unsigned)(rItem->nState - 2) <= 1)
            pKept = rItem;
        else
            rItem->Release();
    }
    if (pKept)
        pKept->Release();
}
