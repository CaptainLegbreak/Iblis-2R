// Clones a node and, recursively, its children: the node's factory makes the copy under the given parent
// (or the source's own parent), the properties are copied, each child is cloned under the copy, and the
// copy is attached and registered.
struct Context_1405F7B30;
struct Node_1405F7B30;
struct Factory_1405F7B30;
struct FactoryVtbl_1405F7B30
{
    void* pfnSlot00;                        // 0x00
    Node_1405F7B30* (*pfnCreate)(Factory_1405F7B30* pFactory, Node_1405F7B30* pParent, Context_1405F7B30* pContext);   // 0x08
};
struct Factory_1405F7B30
{
    const FactoryVtbl_1405F7B30* pVtbl;     // 0x00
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
// 0x00000001405F7B30
Node_1405F7B30* sub_00000001405F7B30(Context_1405F7B30* pContext, Node_1405F7B30* pSource, Node_1405F7B30* pParent)
{
    Factory_1405F7B30* pFactory = pSource->GetFactory();
    // non-original: the address of the slot is taken before the parent is chosen, as the image does
    auto* ppfnCreate = &pFactory->pVtbl->pfnCreate;
    if (!pParent)
        pParent = pSource->pParent;
    Node_1405F7B30* pClone = (*ppfnCreate)(pFactory, pParent, pContext);
    sub_00000001405F78B0(pClone, pSource, pFactory);
    for (unsigned int i = 0; i < pSource->nChildren; ++i)
        sub_00000001405F7B30(reinterpret_cast<Context_1405F7B30*>(pClone), pSource->GetChild(i), nullptr);
    pSource->AddClone(pClone);
    pClone->Attached();
    sub_00000001405F7710(pContext, pClone);
    return pClone;
}
