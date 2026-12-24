#include "D2Assert.h"
struct ItemData_1402E0780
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
    ItemData_1402E0780* pItemData;          // 0x10
};
struct Spec_1402E0780
{
    char pad00[0x40];
    int nQuality;                           // 0x40
};
void sub_00000001402E04B0(Unit** ppItem);   // 0x00000001402E04B0
void sub_00000001402E00C0(Unit* pItem, Spec_1402E0780* pSpec);   // 0x00000001402E00C0
unsigned short sub_000000014022EFB0(Unit* item);   // 0x000000014022EFB0
void sub_0000000140381B10(Unit* pItem, Spec_1402E0780* pSpec);   // 0x0000000140381B10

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
// 0x00000001402E0780
void sub_00000001402E0780(void* pUnused, Spec_1402E0780* pSpec, Unit** ppItem, int* pSeed)
{
    sub_00000001402E04B0(ppItem);
    int nSeed = *pSeed;
    Unit* pItem = *ppItem;
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->dwType == 4);
    D2_ASSERT(pItem->pItemData);
    pItem->pItemData->nFileIndex = nSeed;
    int* pItemSeed = GetSeed(*ppItem);
    pItemSeed[0] = nSeed;
    pItemSeed[1] = 666;
    sub_00000001402E00C0(*ppItem, pSpec);
    SetQuality(*ppItem, 3);
    pSpec->nQuality = 3;
    pItem = *ppItem;
    *pSeed = *GetSeed(pItem);
    sub_000000014022EFB0(pItem);
    sub_0000000140381B10(pItem, pSpec);
}
