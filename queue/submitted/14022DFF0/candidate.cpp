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
struct Record_140214DE0
{
    char _unk0x00[0x12E];
    short wType;                                 // 0x12E
    char _unk0x130[0x23];
    unsigned char b153;                             // 0x153
    char _unk0x154[0x1];
    unsigned char b155;                             // 0x155
};

int sub_0000000140227820(D2UnitStrc* pItem);   // 0x0000000140227820
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0

inline Record_140214DE0* GetItemRecord(D2UnitStrc* pItem)
{
    return sub_0000000140214DE0(pItem->tableIndex, pItem->dwClassId);
}

inline int CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & nFlag;
    return 0;
}

inline int IsType7(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem);
    if (pItem->dwUnitType == 4)
    {
        Record_140214DE0* pRecord = GetItemRecord(pItem);
        D2_ASSERT(pRecord); if (pRecord->wType == 7)
            return 1;
    }
    return 0;
}

inline Record_140214DE0* Record(D2UnitStrc* pItem)
{
    Record_140214DE0* pRecord = GetItemRecord(pItem);
    D2_ASSERT(pRecord);
    return pRecord;
}

inline int CheckValidItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & nFlag;
    return 0;
}

inline bool CheckItemFlagB(D2UnitStrc* pItem, unsigned int nFlag)
{
    return pItem->dwUnitType == 4 && pItem->pItemData && (pItem->pItemData->dwItemFlags & nFlag);
}

// Whether the item passes: not of kind 4, 5 or 6 (0x140227820), without item flags 0x1000, 0x100 or 0x1000000, not of
// record type 7, its record's +0x153 clear and +0x155 set.
// 0x000000014022DFF0
int sub_000000014022DFF0(D2UnitStrc* pItem)
{
    return sub_0000000140227820(pItem) != 4
        && !CheckItemFlag(pItem, 0x1000)
        && !IsType7(pItem)
        && sub_0000000140227820(pItem) != 5
        && sub_0000000140227820(pItem) != 6
        && !CheckValidItemFlag(pItem, 0x100) && !CheckItemFlagB(pItem, 0x1000000)
        && !Record(pItem)->b153
        && GetItemRecord(pItem)->b155;
}
