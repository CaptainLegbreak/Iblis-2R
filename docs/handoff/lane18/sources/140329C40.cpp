#include "D2Assert.h"
struct ItemData_140329C40
{
    int nQuality;                           // 0x00
    int nFirst;                             // 0x04
    int n08;                                // 0x08
    char pad0C[4];
    unsigned int nFileIndex;                // 0x10
};
struct Unit
{
    unsigned int dwType;                    // 0x00
    char pad04[0xC];
    ItemData_140329C40* pItemData;          // 0x10
};
struct Spec_140329C40
{
    char pad00[0x40];
    int nQuality;                           // 0x40
};
void sub_0000000140329970(Unit** ppItem);   // 0x0000000140329970
void sub_0000000140329580(Unit* pItem, Spec_140329C40* pSpec);   // 0x0000000140329580
unsigned short sub_0000000140275C80(Unit* item);   // 0x0000000140275C80
void sub_00000001403CD750(Unit* pItem, Spec_140329C40* pSpec);   // 0x00000001403CD750

inline int* GetSeed(Unit* pItem)
{
    if (pItem && pItem->dwType == 4 && pItem->pItemData)
        return &pItem->pItemData->nFirst;
    return nullptr;
}
inline void SetQuality(Unit* pItem, int nQuality)
{
    if (pItem && pItem->dwType == 4 && pItem->pItemData)
        pItem->pItemData->nQuality = nQuality;
}

// Rolls the item again from the seed it is given and hands back the seed that is left.
// 0x0000000140329C40
void sub_0000000140329C40(void* pUnused, Spec_140329C40* pSpec, Unit** ppItem, int* pSeed)
{
    sub_0000000140329970(ppItem);
    int nSeed = *pSeed;
    Unit* pItem = *ppItem;
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->dwType == 4);
    D2_ASSERT(pItem->pItemData);
    pItem->pItemData->nFileIndex = nSeed;
    int* pItemSeed = GetSeed(*ppItem);
    pItemSeed[0] = nSeed;
    pItemSeed[1] = 666;
    sub_0000000140329580(*ppItem, pSpec);
    SetQuality(*ppItem, 3);
    pSpec->nQuality = 3;
    pItem = *ppItem;
    *pSeed = *GetSeed(pItem);
    sub_0000000140275C80(pItem);
    sub_00000001403CD750(pItem, pSpec);
}
