struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_0000000140CBC3D0();   // 0x0000000140CBC3D0

struct TypeNode_140CD1370
{
    char pad00[0x10];
    TypeNode_140CD1370* pParent;    // 0x10
};

struct Item_140CD1370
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
    virtual TypeNode_140CD1370* GetType();      // 0x58
    char pad08[0x550];
    int nState;                                 // 0x558
};

struct Owner_140CD1370
{
    char pad00[0x58];
    Item_140CD1370** ppItems;   // 0x58
    unsigned long long nItems;  // 0x60
};

inline bool IsA_140CD1370(TypeNode_140CD1370* pType, TypeNode_140CD1370* pWanted)
{
    for (; pType; pType = pType->pParent)
        if (pType == pWanted)
            return true;
    return false;
}
inline Item_140CD1370* Cast_140CD1370(Item_140CD1370* pItem)
{
    if (!pItem)
        return nullptr;
    TypeNode_140CD1370* pWanted = reinterpret_cast<TypeNode_140CD1370*>(sub_0000000140CBC3D0());
    return IsA_140CD1370(pItem->GetType(), pWanted) ? pItem : nullptr;
}

// 0x0000000140CD1370
void sub_0000000140CD1370(Owner_140CD1370* pThis)
{
    Item_140CD1370* pKept = nullptr;
    Item_140CD1370** ppEnd = pThis->ppItems + pThis->nItems;
    for (Item_140CD1370** ppItem = pThis->ppItems; ppItem != ppEnd; ++ppItem)
    {
        Item_140CD1370* pItem = Cast_140CD1370(*ppItem);
        if (pItem)
        {
            if (pItem->nState == 2 || pItem->nState == 3)
                pKept = pItem;
            else
                pItem->Release();
        }
        else
            (*ppItem)->Release();
    }
    if (pKept)
        pKept->Release();
}
