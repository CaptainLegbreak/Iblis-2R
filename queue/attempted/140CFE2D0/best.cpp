struct sub_0000000140CFE2D0_Node { char pad[0x10]; sub_0000000140CFE2D0_Node* pNext; };
struct sub_0000000140CFE2D0_Item
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10();
    virtual sub_0000000140CFE2D0_Node* GetFirst();
};
sub_0000000140CFE2D0_Node* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs returns the node this list is compared against

struct sub_0000000140CFE2D0_Obj
{
    char pad0[0x58];
    sub_0000000140CFE2D0_Item** ppItems;
    unsigned long long nCount;
};

// 0x0000000140CFE2D0
sub_0000000140CFE2D0_Item* sub_0000000140CFE2D0(sub_0000000140CFE2D0_Obj* pThis)
{
    if (!(pThis->nCount > 0))
        return 0;
    sub_0000000140CFE2D0_Item* pItem = *pThis->ppItems;
    if (!pItem)
        return 0;
    sub_0000000140CFE2D0_Node* pTarget = sub_0000000140675C90();
    for (sub_0000000140CFE2D0_Node* pNode = pItem->GetFirst(); pNode; pNode = pNode->pNext)
        if (pNode == pTarget)
            return pItem;
    return 0;
}
