struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550

struct Type_140D37D60
{
    char pad0[0x10];
    Type_140D37D60* pBase;          // 0x10
};

Type_140D37D60* sub_00000001404E0450();   // 0x00000001404E0450
// iblis: differs the one verified caller discards the result; here the returned type descriptor is used

struct Node_140D37D60
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Refresh();                 // 0x30
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual Type_140D37D60* GetType();      // 0x58
};

struct Child_140D37D60
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Refresh();                 // 0x30
    char pad08[0x50 - 0x08];
    bool bActive;                           // 0x50
};

struct ChildArray_140D37D60
{
    Child_140D37D60** pData;
    unsigned long long nCount;
    Child_140D37D60** begin() { return pData; }
    Child_140D37D60** end() { return pData + nCount; }
};

struct Owner_140D37D60
{
    char pad0[0x30];
    D2Object140D33A80Strc* pScene;          // 0x30
    char pad38[0x58 - 0x38];
    ChildArray_140D37D60 tChildren;         // 0x58
    char pad68[0xC0 - 0x68];
    Node_140D37D60* pPlayer;                // 0xC0
};

inline bool IsA_140D37D60(Node_140D37D60* pNode, Type_140D37D60* pType)
{
    for (Type_140D37D60* pCurrent = pNode->GetType(); pCurrent; pCurrent = pCurrent->pBase)
    {
        if (pCurrent == pType)
            return true;
    }
    return false;
}

// Finds the scene's "Player" node (kept only when it is of the player type), then refreshes every active child.
// 0x0000000140D37D60
void sub_0000000140D37D60(Owner_140D37D60* pOwner)
{
    Node_140D37D60* pNode = static_cast<Node_140D37D60*>(((void*)sub_0000000140667550((Object_0000000140667550*)pOwner->pScene, "Player")));
    pOwner->pPlayer = (pNode && IsA_140D37D60(pNode, sub_00000001404E0450())) ? pNode : nullptr;
    for (Child_140D37D60* pChild : pOwner->tChildren)
    {
        if (pChild->bActive)
            pChild->Refresh();
    }
}
