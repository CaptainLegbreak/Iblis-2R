// Drops the items listed in the trade table from the client: for each listed item id, the item (if the client has
// it) is first detached from its owner when that owner is the given unit's own object, then unlinked from the
// client's item list and freed; the trade table is emptied at the end.
struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970

struct ItemData_14015D7E0
{
    char pad00[0xA0];
    void* pOwner;                           // 0xA0
};
struct Unit
{
    int dwUnitType;                         // 0x000
    char pad004[4];
    unsigned int dwUnitId;                  // 0x008
    char pad00C[4];
    ItemData_14015D7E0* pItemData;          // 0x010
    char pad018[0x158 - 0x18];
    Unit* pListNext;                        // 0x158
};
Unit* sub_0000000140067470(int nValue, int nType);   // 0x0000000140067470
// iblis: differs the unit it finds is used here
Unit** sub_000000014006CEB0(int nType);   // 0x000000014006CEB0
void sub_0000000140069B10(Unit* pUnit);   // 0x0000000140069B10
void sub_000000014023DD50(Unit*);   // 0x000000014023DD50
void sub_0000000140160010();   // 0x0000000140160010

struct Node
{
    Node* next;                             // 0x00
    unsigned int nKey;                      // 0x08
    unsigned int nItemId;                   // 0x0C
};
extern unsigned long long g_00000001418FC798;   // 0x00000001418FC798
extern Node** g_00000001418FC7A0;   // 0x00000001418FC7A0

// 0x000000014015D7E0
void sub_000000014015D7E0(Unit_140236970* pUnit)
{
    void* pOwner = sub_0000000140236970(pUnit);
    Node** ppBucket = g_00000001418FC7A0;
    if (ppBucket)
    {
        Node** ppEnd = ppBucket + g_00000001418FC798;
        Node* pNode = *ppBucket;
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
        while (pNode)
        {
            const unsigned int nId = pNode->nItemId;
            Unit* pItem = sub_0000000140067470(nId, 4);
            if (pItem)
            {
                if (pOwner && pItem->dwUnitType == 4)
                {
                    ItemData_14015D7E0* pData = pItem->pItemData;
                    if (pData)
                    {
                        void** ppItemOwner = &pData->pOwner;
                        if (ppItemOwner && *ppItemOwner == pOwner)
                            sub_000000014023DD50(pItem);
                    }
                }
                Unit** ppHead = &sub_000000014006CEB0(4)[nId & 0x7F];
                Unit* pPrevious = nullptr;
                for (Unit* p = *ppHead; p; p = p->pListNext)
                {
                    if (p->dwUnitId == nId && p->dwUnitType == 4)
                    {
                        if (!pPrevious)
                            *ppHead = p->pListNext;
                        else
                            pPrevious->pListNext = p->pListNext;
                        sub_0000000140069B10(p);
                        break;
                    }
                    pPrevious = p;
                }
            }
            pNode = pNode->next;
            if (!pNode)
            {
                for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
                {
                    pNode = *ppBucket;
                    if (pNode)
                        break;
                }
            }
        }
    }
    sub_0000000140160010();
}
