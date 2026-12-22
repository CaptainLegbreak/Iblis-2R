// Clones every node of a list, with its children, under another object's node context: what 0x140667470 does with no parent given.

struct Context_140667470;
struct Node_140667470;
typedef Node_140667470* (*Create_14066D050)(struct Factory_140667470* pFactory, Node_140667470* pParent, Context_140667470* pContext);
struct FactoryVtbl_14066D050
{
    void* pfnSlot00;                        // 0x00
    Create_14066D050 pfnCreate;             // 0x08
};
struct Factory_140667470
{
    const FactoryVtbl_14066D050* pVtbl;     // 0x00
};
struct Node_140667470
{
    virtual void Slot00();
    virtual void Attached();                                // 0x08
    virtual void Slot10(); virtual void Slot18(); virtual void Slot20();
    virtual void AddClone(Node_140667470* pClone);          // 0x28
    virtual void Slot30(); virtual void Slot38(); virtual void Slot40(); virtual void Slot48(); virtual void Slot50();
    virtual Factory_140667470* GetFactory();                // 0x58
    Node_140667470* pParent;                                // 0x08
    char unk0x10[0x58 - 0x10];
    Node_140667470** ppChildren;                            // 0x58
    unsigned long long nChildren;                           // 0x60
    Node_140667470* GetChild(int nIndex)
    {
        if (nIndex < 0 || (unsigned int)nIndex >= nChildren)
            return nullptr;
        return ppChildren[nIndex];
    }
};
void sub_00000001406671F0(Node_140667470* pClone, Node_140667470* pSource, Factory_140667470* pFactory);   // 0x00000001406671F0
void sub_0000000140667050(Context_140667470* pContext, Node_140667470* pClone);   // 0x0000000140667050
Node_140667470* sub_0000000140667470(Context_140667470* pContext, Node_140667470* pSource, Node_140667470* pParent);   // 0x0000000140667470

inline Node_140667470* Clone_14066D050(Context_140667470* pContext, Node_140667470* pSource, Node_140667470* pParent)
{
    Factory_140667470* pFactory = pSource->GetFactory();
    // non-original: the function is read before the parent is chosen, as the image does
    Create_14066D050 pfnCreate = pFactory->pVtbl->pfnCreate;
    Node_140667470* pClone = pfnCreate(pFactory, pParent ? pParent : pSource->pParent, pContext);
    sub_00000001406671F0(pClone, pSource, pFactory);
    for (unsigned int i = 0; i < pSource->nChildren; ++i)
        sub_0000000140667470(reinterpret_cast<Context_140667470*>(pClone), pSource->GetChild(i), nullptr);
    pSource->AddClone(pClone);
    pClone->Attached();
    sub_0000000140667050(pContext, pClone);
    return pClone;
}
struct Target_14066D050
{
    char unk0x000[0x718];
    char tContext[0x58];                    // 0x718
    Node_140667470** ppNodes;               // 0x770
    unsigned long long nNodes;              // 0x778

    Node_140667470* GetNode(int nIndex)
    {
        if (nIndex < 0 || (unsigned int)nIndex >= nNodes)
            return nullptr;
        return ppNodes[nIndex];
    }
};

// 0x000000014066D050
void sub_000000014066D050(Target_14066D050* pThis, Target_14066D050* pTo)
{
    for (unsigned int i = 0; i < pThis->nNodes; ++i)
    {
        Context_140667470* pContext = reinterpret_cast<Context_140667470*>(pTo->tContext);
        Clone_14066D050(pContext, pThis->GetNode(i), nullptr);
    }
}
