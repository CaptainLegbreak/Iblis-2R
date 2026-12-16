#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct ItemData_140295D90
{
    char unk0x00[0x18];
    uint32_t dwItemFlags;                   // 0x18
};

struct Unit_140295D90
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    char unk0x08[0x0C - 0x08];
    int dwAnimMode;                         // 0x0C
    ItemData_140295D90* pItemData;          // 0x10
    char unk0x18[0x124 - 0x18];
    uint8_t nFlags124;                      // 0x124
    char unk0x125[0x1BD - 0x125];
    uint8_t nVersion;                       // 0x1BD
};

struct Record_14025BCE0
{
    char unk0x00[0xE4];
    uint8_t nFlags;                         // 0xE4
};

inline uint32_t CheckItemFlag_140295D90(Unit_140295D90* pItem, uint32_t dwFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}

Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int dwClassId);   // 0x000000014025BCE0

// True for an item whose record has flag 2, with unit flag 2, in mode 3 and item-data flag 0x10.
// 0x0000000140295D90
bool sub_0000000140295D90(Unit_140295D90* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return false;

    Record_14025BCE0* pItemsTxtRecord = sub_000000014025BCE0(pItem->nVersion, pItem->dwClassId);
    D2_ASSERT(pItemsTxtRecord);
    if ((pItemsTxtRecord->nFlags & 2) && (pItem->nFlags124 & 2) && pItem->dwAnimMode == 3
        && CheckItemFlag_140295D90(pItem, 0x10))
        return true;
    return false;
}
