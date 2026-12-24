// Depth-first search of a node's children for the first one whose type is, or derives from, the type that
// sub_140C8CD00 returns; returns it, or null.
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_0000000140C8CD00();   // 0x0000000140C8CD00

// A type descriptor seen through its base-type link.
struct TypeInfo_140C2E690
{
    char unk0x00[0x10];
    TypeInfo_140C2E690* pBase;              // 0x10
};

struct Node_140C2E690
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
    virtual TypeInfo_140C2E690* GetType();

    char unk0x08[0x58 - 0x08];
    Node_140C2E690** ppChildren;            // 0x58
    unsigned long long nChildren;           // 0x60
};

static inline bool IsA_140C2E690(Node_140C2E690* pNode)
{
    if (!pNode)
        return false;
    TypeInfo_140C2E690* pWanted = (TypeInfo_140C2E690*)sub_0000000140C8CD00();
    for (TypeInfo_140C2E690* pType = pNode->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// 0x0000000140C2E690
Node_140C2E690* sub_0000000140C2E690(Node_140C2E690* pNode)
{
    Node_140C2E690* pFound = nullptr;
    for (int i = 0; (unsigned long long)i < pNode->nChildren && !pFound; ++i)
    {
        pFound = pNode->ppChildren[i];
        if (!IsA_140C2E690(pFound))
        {
            Node_140C2E690* pChild = pNode->ppChildren[i];
            pFound = sub_0000000140C2E690(pChild);
        }
    }
    return pFound;
}
