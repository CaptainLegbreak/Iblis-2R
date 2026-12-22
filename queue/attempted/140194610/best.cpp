// Drops the items listed in the trade table from the client: for each listed item id, the item (if the client has
// it) is first detached from its owner when that owner is the given unit's own object, then unlinked from the
// client's item list and freed; the trade table is emptied at the end.
struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0

struct ItemData_140194610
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
    ItemData_140194610* pItemData;          // 0x010
    char pad018[0x158 - 0x18];
    Unit* pListNext;                        // 0x158
};
Unit* sub_000000014006E4F0(int nValue, int nType);   // 0x000000014006E4F0
// iblis: differs the unit it finds is used here
Unit** sub_000000014006CEB0(int nType);   // 0x000000014006CEB0
void sub_0000000140071550(Unit* pUnit);   // 0x0000000140071550
void sub_0000000140284D40(Unit*);   // 0x0000000140284D40
void sub_000000014019B2F0();   // 0x000000014019B2F0

struct Node
{
    Node* next;                             // 0x00
    unsigned int nKey;                      // 0x08
    unsigned int nItemId;                   // 0x0C
};
extern unsigned long long g_00000001419EB808;   // 0x00000001419EB808
extern Node** g_00000001419EB810;   // 0x00000001419EB810

// 0x0000000140194610
void sub_0000000140194610(Unit_14027D6D0* pUnit)
{
    void* pOwner = sub_000000014027D6D0(pUnit);
    Node** ppBucket = g_00000001419EB810;
    if (ppBucket)
    {
        Node** ppEnd = ppBucket + g_00000001419EB808;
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
            Unit* pItem = sub_000000014006E4F0(nId, 4);
            if (pItem)
            {
                if (pOwner && pItem->dwUnitType == 4)
                {
                    ItemData_140194610* pData = pItem->pItemData;
                    if (pData)
                    {
                        void** ppItemOwner = &pData->pOwner;
                        if (ppItemOwner && *ppItemOwner == pOwner)
                            sub_0000000140284D40(pItem);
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
                        sub_0000000140071550(p);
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
    sub_000000014019B2F0();
}
