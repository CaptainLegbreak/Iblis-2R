// Clones every node of a list, with its children, under another object's node context: what 0x1405F7B30 does with no parent given.

struct Context_1405F7B30;
struct Node_1405F7B30;
typedef Node_1405F7B30* (*Create_1405FD710)(struct Factory_1405F7B30* pFactory, Node_1405F7B30* pParent, Context_1405F7B30* pContext);
struct FactoryVtbl_1405FD710
{
    void* pfnSlot00;                        // 0x00
    Create_1405FD710 pfnCreate;             // 0x08
};
struct Factory_1405F7B30
{
    const FactoryVtbl_1405FD710* pVtbl;     // 0x00
};
struct Node_1405F7B30
{
    virtual void Slot00();
    virtual void Attached();                                // 0x08
    virtual void Slot10(); virtual void Slot18(); virtual void Slot20();
    virtual void AddClone(Node_1405F7B30* pClone);          // 0x28
    virtual void Slot30(); virtual void Slot38(); virtual void Slot40(); virtual void Slot48(); virtual void Slot50();
    virtual Factory_1405F7B30* GetFactory();                // 0x58
    Node_1405F7B30* pParent;                                // 0x08
    char unk0x10[0x58 - 0x10];
    Node_1405F7B30** ppChildren;                            // 0x58
    unsigned long long nChildren;                           // 0x60
    Node_1405F7B30* GetChild(int nIndex)
    {
        if (nIndex < 0 || (unsigned int)nIndex >= nChildren)
            return nullptr;
        return ppChildren[nIndex];
    }
};
void sub_00000001405F78B0(Node_1405F7B30* pClone, Node_1405F7B30* pSource, Factory_1405F7B30* pFactory);   // 0x00000001405F78B0
void sub_00000001405F7710(Context_1405F7B30* pContext, Node_1405F7B30* pClone);   // 0x00000001405F7710
Node_1405F7B30* sub_00000001405F7B30(Context_1405F7B30* pContext, Node_1405F7B30* pSource, Node_1405F7B30* pParent);   // 0x00000001405F7B30

inline Node_1405F7B30* Clone_1405FD710(Context_1405F7B30* pContext, Node_1405F7B30* pSource, Node_1405F7B30* pParent)
{
    Factory_1405F7B30* pFactory = pSource->GetFactory();
    // non-original: the function is read before the parent is chosen, as the image does
    Create_1405FD710 pfnCreate = pFactory->pVtbl->pfnCreate;
    Node_1405F7B30* pClone = pfnCreate(pFactory, pParent ? pParent : pSource->pParent, pContext);
    sub_00000001405F78B0(pClone, pSource, pFactory);
    for (unsigned int i = 0; i < pSource->nChildren; ++i)
        sub_00000001405F7B30(reinterpret_cast<Context_1405F7B30*>(pClone), pSource->GetChild(i), nullptr);
    pSource->AddClone(pClone);
    pClone->Attached();
    sub_00000001405F7710(pContext, pClone);
    return pClone;
}
struct Target_1405FD710
{
    char unk0x000[0x718];
    char tContext[0x58];                    // 0x718
    Node_1405F7B30** ppNodes;               // 0x770
    unsigned long long nNodes;              // 0x778

    Node_1405F7B30* GetNode(int nIndex)
    {
        if (nIndex < 0 || (unsigned int)nIndex >= nNodes)
            return nullptr;
        return ppNodes[nIndex];
    }
};

// 0x00000001405FD710
void sub_00000001405FD710(Target_1405FD710* pThis, Target_1405FD710* pTo)
{
    for (unsigned int i = 0; i < pThis->nNodes; ++i)
    {
        Context_1405F7B30* pContext = reinterpret_cast<Context_1405F7B30*>(pTo->tContext);
        Clone_1405FD710(pContext, pThis->GetNode(i), nullptr);
    }
}
