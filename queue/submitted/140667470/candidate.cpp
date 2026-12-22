// Clones a node and, recursively, its children: the node's factory makes the copy under the given parent
// (or the source's own parent), the properties are copied, each child is cloned under the copy, and the
// copy is attached and registered.
struct Context_140667470;
struct Node_140667470;
struct Factory_140667470;
struct FactoryVtbl_140667470
{
    void* pfnSlot00;                        // 0x00
    Node_140667470* (*pfnCreate)(Factory_140667470* pFactory, Node_140667470* pParent, Context_140667470* pContext);   // 0x08
};
struct Factory_140667470
{
    const FactoryVtbl_140667470* pVtbl;     // 0x00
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
// 0x0000000140667470
Node_140667470* sub_0000000140667470(Context_140667470* pContext, Node_140667470* pSource, Node_140667470* pParent)
{
    Factory_140667470* pFactory = pSource->GetFactory();
    // non-original: the address of the slot is taken before the parent is chosen, as the image does
    auto* ppfnCreate = &pFactory->pVtbl->pfnCreate;
    if (!pParent)
        pParent = pSource->pParent;
    Node_140667470* pClone = (*ppfnCreate)(pFactory, pParent, pContext);
    sub_00000001406671F0(pClone, pSource, pFactory);
    for (unsigned int i = 0; i < pSource->nChildren; ++i)
        sub_0000000140667470(reinterpret_cast<Context_140667470*>(pClone), pSource->GetChild(i), nullptr);
    pSource->AddClone(pClone);
    pClone->Attached();
    sub_0000000140667050(pContext, pClone);
    return pClone;
}
