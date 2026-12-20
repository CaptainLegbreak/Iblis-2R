#include "D2Assert.h"
#include <stdint.h>

struct D2ItemDataStrc
{
    char _unk0x00[0x18];
    unsigned int dwItemFlags;                       // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                                 // 0x00
    uint32_t dwClassId;                             // 0x04
    char _unk0x08[0x8];
    D2ItemDataStrc* pItemData;                      // 0x10
    char _unk0x18[0x1A5];
    unsigned char tableIndex;                       // 0x1BD
};

// An items.txt record (0x1C0 bytes).
struct Record_14025BCE0
{
    char _unk0x00[0x12E];
    short nType12E;                                 // 0x12E
    char _unk0x130[0x23];
    unsigned char b153;                             // 0x153
    char _unk0x154[0x1];
    unsigned char b155;                             // 0x155
};

int sub_000000014026E6D0(D2UnitStrc* pItem);   // 0x000000014026E6D0
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0

inline Record_14025BCE0* GetItemRecord(D2UnitStrc* pItem)
{
    return sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
}

inline int CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & nFlag;
    return 0;
}

inline int HasFlag1000(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem);
    return CheckItemFlag(pItem, 0x1000);
}

inline int IsType7(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem);
    if (pItem->dwUnitType == 4)
    {
        Record_14025BCE0* pRecord = GetItemRecord(pItem);
        if (pRecord && pRecord->nType12E == 7)
            return 1;
    }
    return 0;
}

// Whether the item passes: not of kind 4, 5 or 6 (0x14026E6D0), without item flags 0x1000, 0x100 or 0x1000000, not of
// record type 7, its record's +0x153 clear and +0x155 set.
// 0x0000000140274C10
int sub_0000000140274C10(D2UnitStrc* pItem)
{
    if (sub_000000014026E6D0(pItem) == 4)
        return 0;
    if (HasFlag1000(pItem))
        return 0;
    if (IsType7(pItem))
        return 0;
    if (sub_000000014026E6D0(pItem) == 5)
        return 0;
    if (sub_000000014026E6D0(pItem) == 6)
        return 0;
    if (pItem->dwUnitType == 4 && pItem->pItemData)
    {
        if (CheckItemFlag(pItem, 0x100))
            return 0;
        if (pItem->pItemData->dwItemFlags & 0x1000000)
            return 0;
    }
    Record_14025BCE0* pRecord = GetItemRecord(pItem);
    D2_ASSERT(pRecord);
    if (pRecord->b153)
        return 0;
    if (!GetItemRecord(pItem)->b155)
        return 0;
    return 1;
}
