#include "D2Assert.h"

struct D2StatListStrc
{
    char p00[0x1C];
    int dwFlags;                            // 0x1C
    char p20[0x48];
    D2StatListStrc* pPrevLink;              // 0x68
    char p70[0x60];
    D2StatListStrc* first;            // 0xD0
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
    unsigned int id;                  // 0x08
    char p0C[0x04];
    D2ItemDataStrc* pItemData;              // 0x10
    char p18[0x70];
    D2StatListStrc* stats;            // 0x88
};

struct D2GameStrc
{
    char p000[0x104];
    unsigned char nSlot;                     // 0x104
    char p105[0x01];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct Record_14025BCE0
{
    char p000[0x13A];
    unsigned char nFlag13A;                     // 0x13A
    unsigned char nFlag13B;                     // 0x13B
};

void sub_000000014032ADE0(unsigned char nVersion, D2UnitStrc* pItem);   // 0x000000014032ADE0
// iblis: differs this caller sets only the version and the item
int sub_0000000140329EE0(D2GameStrc* pGame, D2UnitStrc** ppItem, void* pSource);   // 0x0000000140329EE0
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
D2StatListStrc* AllocState(unsigned nFlags, unsigned nTimeout, int nType, unsigned nId);   // 0x0000000140253420
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
struct StatList;
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220

static __forceinline D2StatListStrc* GetStatListWithFlag(D2UnitStrc* pUnit, int nFlag)
{
    D2_ASSERT(pUnit);
    D2StatListStrc* pList = pUnit->stats;
    if (!pList || pList->dwFlags >= 0)
        return nullptr;
    D2StatListStrc* p = pList->first;
    while (p)
    {
        if (p->dwFlags & nFlag)
            return p;
        p = p->pPrevLink;
    }
    return p;
}

inline int ClassId(D2UnitStrc* p)
{
    int n = -1;
    if (p)
        n = p->dwClassId;
    return n;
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
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pGame->nItemsTxtVersion, ClassId(*ppItem));
        if (pRecord && pRecord->nFlag13A && pRecord->nFlag13B)
        {
            D2StatListStrc* pList = GetStatListWithFlag(*ppItem, 0x40);
            if (!pList)
            {
                pList = AllocState(0x40, 0, 4, (*ppItem)->id);
                Merge(*ppItem, pList, 1);
            }
            if (pList)
                STATLIST_SetStatValue(pGame->nItemsTxtVersion, (StatList*)pList, 0x164, pGame->nSlot, 0);
            D2UnitStrc* pItem = *ppItem;
            if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
                pItem->pItemData->dwItemFlags |= 0x10;
        }
    }
    return nResult;
}
