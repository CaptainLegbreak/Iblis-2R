#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2ItemDataStrc
{
    char unk0x00[0x18];
    uint32_t dwItemFlags;                   // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    char unk0x08[0x08];
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x1BD - 0x18];
    unsigned char tableIndex;               // 0x1BD
};

struct Unit;
struct Unit_14027D6D0;

struct Record_14025BCE0
{
    char unk0x00[0x80];
    uint32_t dwCode;                        // 0x80
    char unk0x84[0x13A - 0x84];
    unsigned char bFlag13A;                 // 0x13A
};

struct Link_14027D6D0
{
    uint32_t dwMagic;                       // 0x00
    char unk0x04[0x0C];
    D2UnitStrc* pUnit;                      // 0x10
};

Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
int sub_000000014026E6D0(D2UnitStrc* pItem);                                // 0x000000014026E6D0
unsigned char sub_0000000140272940(Unit* item);                             // 0x0000000140272940
int sub_0000000140272A50(D2UnitStrc* pItem);                                // 0x0000000140272A50
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);                          // 0x000000014027D6D0

inline bool ITEMS_CheckItemFlag(D2UnitStrc* pItem, uint32_t dwFlag)
{
    return pItem && pItem->dwUnitType == 4 && pItem->pItemData && (pItem->pItemData->dwItemFlags & dwFlag);
}

// 0x0000000140274D40
int sub_0000000140274D40(D2UnitStrc* pItem)
{
    if (sub_000000014026E6D0(pItem) == 4)
        return 0;

    if (ITEMS_CheckItemFlag(pItem, 0x1000))
        return 0;

    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem ? pItem->tableIndex : 0, pItem ? pItem->dwClassId : -1);
    if (pRecord->bFlag13A)
    {
        D2_ASSERT(pItem);
        D2_ASSERT(pItem->dwUnitType == 4);
        Record_14025BCE0* pItemRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
        if (!pItemRecord || pItemRecord->dwCode != ' gel')
            return 0;
    }

    if (ITEMS_CheckItemFlag(pItem, 0x100))
        return 0;

    Link_14027D6D0* pLink = (Link_14027D6D0*)sub_000000014027D6D0((Unit_14027D6D0*)pItem);
    if (pLink && pLink->dwMagic == 0x1020304 && pLink->pUnit && pLink->pUnit->dwUnitType == 4)
        return 0;

    if (ITEMS_CheckItemFlag(pItem, 0x800))
        return 0;

    if (!sub_0000000140272940((Unit*)pItem))
        return 0;

    if (sub_0000000140272A50(pItem))
        return 0;

    return 1;
}
