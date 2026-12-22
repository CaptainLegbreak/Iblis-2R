// Depth-first search of a node's children for the first one whose type is, or derives from, the type that
// sub_140D0F660 returns; returns it, or null.
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_0000000140D0F660();   // 0x0000000140D0F660

// A type descriptor seen through its base-type link.
struct TypeInfo_140CAA280
{
    char unk0x00[0x10];
    TypeInfo_140CAA280* pBase;              // 0x10
};

struct Node_140CAA280
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual TypeInfo_140CAA280* GetType();

    char unk0x08[0x58 - 0x08];
    Node_140CAA280** ppChildren;            // 0x58
    unsigned long long nChildren;           // 0x60
};

static inline bool IsA_140CAA280(Node_140CAA280* pNode)
{
    if (!pNode)
        return false;
    TypeInfo_140CAA280* pWanted = (TypeInfo_140CAA280*)sub_0000000140D0F660();
    for (TypeInfo_140CAA280* pType = pNode->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// 0x0000000140CAA280
Node_140CAA280* sub_0000000140CAA280(Node_140CAA280* pNode)
{
    Node_140CAA280* pFound = nullptr;
    for (int i = 0; (unsigned long long)i < pNode->nChildren && !pFound; ++i)
    {
        pFound = pNode->ppChildren[i];
        if (!IsA_140CAA280(pFound))
        {
            Node_140CAA280* pChild = pNode->ppChildren[i];
            pFound = sub_0000000140CAA280(pChild);
        }
    }
    return pFound;
}
