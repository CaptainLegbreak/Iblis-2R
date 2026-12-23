// Runs sub_0000000140362C30 on a node, then on each of its siblings (the parent's other children) while the parent's
// limit at +0x08 stays above its count at +0x04.
struct D2PlayerPetEntryStrc
{
    char unk0x00[0x04];
    int nCount;                             // 0x04
    int nLimit;                             // 0x08
    char unk0x0C[0x10 - 0x0C];
    D2PlayerPetEntryStrc* pLink;                  // 0x10  parent, or the first child of a parent
    D2PlayerPetEntryStrc* pNext;                  // 0x18
};

struct D2GameStrc;
struct D2UnitStrc;
void sub_0000000140362C30(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2PlayerPetEntryStrc* pEntry, int nDelta);   // 0x0000000140362C30

// 0x0000000140362D30
void sub_0000000140362D30(void* pFirst, void* pSecond, D2PlayerPetEntryStrc* pNode)
{
    D2PlayerPetEntryStrc* pParent = pNode->pLink;
    sub_0000000140362C30((D2GameStrc*)pFirst, (D2UnitStrc*)pSecond, pNode, 0);
    if (!pParent)
        return;

    for (D2PlayerPetEntryStrc* pChild = pParent->pLink; pChild; pChild = pChild->pNext)
    {
        if (pParent->nLimit <= pParent->nCount)
            break;
        if (pChild != pNode)
            sub_0000000140362C30((D2GameStrc*)pFirst, (D2UnitStrc*)pSecond, pChild, 0);
    }
}
