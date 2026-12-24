#include "D2Assert.h"

struct Item_1401F7C30
{
    char pad00[0x54];
    unsigned char nFlags;   // 0x54
};

struct Owner_1401F7C30
{
    char pad00[0x18];
    unsigned int nCount;    // 0x18
};

struct List_1401F7C30
{
    Item_1401F7C30** ppItems;   // 0x00
    char pad08[0x10];
    Owner_1401F7C30* pOwner;    // 0x18
    char pad20[0x20];
    unsigned int nCount;        // 0x40
};

// Whether the list holds as many items as its owner expects and every one has flag bit 0 set.
// 0x00000001401F7C30
int sub_00000001401F7C30(List_1401F7C30* pList)
{
    if (!pList) { FOG_DisplayHalt(6, (const char*)pList, FOG_GetReturnAddress(), 0); exit(-1); }
    if (pList->nCount != pList->pOwner->nCount)
        return 0;
    for (unsigned int i = 0; i < pList->nCount; ++i)
    {
        Item_1401F7C30* pItem = pList->ppItems[i];
        if (!pItem) { FOG_DisplayHalt(6, (const char*)pItem, FOG_GetReturnAddress(), 0); exit(-1); }
        if (!(pItem->nFlags & 1))
            return 0;
    }
    return 1;
}
