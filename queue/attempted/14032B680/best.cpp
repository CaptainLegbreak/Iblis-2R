#include "D2Assert.h"

struct D2StatListStrc
{
    char p00[0x1C];
    int dwFlags;                            // 0x1C
    char p20[0x48];
    D2StatListStrc* pPrevLink;              // 0x68
    char p70[0x60];
    D2StatListStrc* pMyLastList;            // 0xD0
};

struct D2ItemDataStrc
{
    char p00[0x18];
    unsigned int dwItemFlags;               // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char p0C[0x04];
    D2ItemDataStrc* pItemData;              // 0x10
    char p18[0x70];
    D2StatListStrc* pStatListEx;            // 0x88
};

struct D2GameStrc
{
    char p000[0x104];
    unsigned char n104;                     // 0x104
    char p105[0x01];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct Record_14025BCE0
{
    char p000[0x13A];
    unsigned char b13A;                     // 0x13A
    unsigned char b13B;                     // 0x13B
};

void sub_000000014032ADE0(unsigned char nVersion, D2UnitStrc* pItem);   // 0x000000014032ADE0
int sub_0000000140329EE0(D2GameStrc* pGame, D2UnitStrc** ppItem, void* pSource);   // 0x0000000140329EE0
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
D2StatListStrc* sub_0000000140253420(unsigned nFlags, unsigned nTimeout, int nType, unsigned nId);   // 0x0000000140253420
void sub_0000000140253E30(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
int STATLIST_SetStatValue(unsigned char nVersion, D2StatListStrc* pList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220

static __forceinline D2StatListStrc* GetStatListWithFlag(D2UnitStrc* pUnit, int nFlag)
{
    D2_ASSERT(pUnit);
    D2StatListStrc* pList = pUnit->pStatListEx;
    if (pList && pList->dwFlags < 0)
    {
        for (D2StatListStrc* p = pList->pMyLastList; p; p = p->pPrevLink)
        {
            if (p->dwFlags & nFlag)
                return p;
        }
    }
    return nullptr;
}

// Runs the item through 0x14032ADE0 and, with a source, 0x140329EE0; items whose record has both flags 0x13A and 0x13B
// then get stat 0x164 set from the game's byte at 0x104 in their 0x40 stat list, and are marked with item flag 0x10.
// 0x000000014032B680
int sub_000000014032B680(D2GameStrc* pGame, D2UnitStrc** ppItem, void* pSource, int bApply)
{
    sub_000000014032ADE0(pGame->nItemsTxtVersion, *ppItem);
    int nResult = 1;
    if (bApply && pSource)
    {
        nResult = sub_0000000140329EE0(pGame, ppItem, pSource);
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pGame->nItemsTxtVersion, *ppItem ? (*ppItem)->dwClassId : -1);
        if (pRecord && pRecord->b13A && pRecord->b13B)
        {
            D2StatListStrc* pList = GetStatListWithFlag(*ppItem, 0x40);
            if (!pList)
            {
                pList = sub_0000000140253420(0x40, 0, 4, (*ppItem)->dwUnitId);
                sub_0000000140253E30(*ppItem, pList, 1);
            }
            if (pList)
                STATLIST_SetStatValue(pGame->nItemsTxtVersion, pList, 0x164, pGame->n104, 0);
            D2UnitStrc* pItem = *ppItem;
            if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
                pItem->pItemData->dwItemFlags |= 0x10;
        }
    }
    return nResult;
}
