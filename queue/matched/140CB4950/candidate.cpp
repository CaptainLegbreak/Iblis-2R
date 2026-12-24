struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10

struct Type_140CB4950
{
    char pad0[0x10];
    Type_140CB4950* pBase;          // 0x10
};

Type_140CB4950* sub_0000000140493C70();   // 0x0000000140493C70
// iblis: differs the one verified caller discards the result; here the returned type descriptor is used

struct Node_140CB4950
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
    virtual Type_140CB4950* GetType();      // 0x58
};

struct Child_140CB4950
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

struct ChildArray_140CB4950
{
    Child_140CB4950** pData;
    unsigned long long nCount;
    Child_140CB4950** begin() { return pData; }
    Child_140CB4950** end() { return pData + nCount; }
};

struct Owner_140CB4950
{
    char pad0[0x30];
    D2Object140CB0CD0Strc* pScene;          // 0x30
    char pad38[0x58 - 0x38];
    ChildArray_140CB4950 tChildren;         // 0x58
    char pad68[0xC0 - 0x68];
    Node_140CB4950* pPlayer;                // 0xC0
};

inline bool IsA_140CB4950(Node_140CB4950* pNode, Type_140CB4950* pType)
{
    for (Type_140CB4950* pCurrent = pNode->GetType(); pCurrent; pCurrent = pCurrent->pBase)
    {
        if (pCurrent == pType)
            return true;
    }
    return false;
}

// Finds the scene's "Player" node (kept only when it is of the player type), then refreshes every active child.
// 0x0000000140CB4950
void sub_0000000140CB4950(Owner_140CB4950* pOwner)
{
    Node_140CB4950* pNode = static_cast<Node_140CB4950*>(((void*)sub_00000001405F7C10((Object_00000001405F7C10*)pOwner->pScene, "Player")));
    pOwner->pPlayer = (pNode && IsA_140CB4950(pNode, sub_0000000140493C70())) ? pNode : nullptr;
    for (Child_140CB4950* pChild : pOwner->tChildren)
    {
        if (pChild->bActive)
            pChild->Refresh();
    }
}
