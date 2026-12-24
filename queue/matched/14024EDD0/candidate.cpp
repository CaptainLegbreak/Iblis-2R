#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct ItemData_14024EDD0
{
    char unk0x00[0x18];
    uint32_t dwItemFlags;                   // 0x18
};

struct Unit_14024EDD0
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    char unk0x08[0x0C - 0x08];
    int dwAnimMode;                         // 0x0C
    ItemData_14024EDD0* pItemData;          // 0x10
    char unk0x18[0x124 - 0x18];
    uint8_t nFlags124;                      // 0x124
    char unk0x125[0x1BD - 0x125];
    uint8_t nVersion;                       // 0x1BD
};

struct Record_140214DE0
{
    char unk0x00[0xE4];
    uint8_t nFlags;                         // 0xE4
};

inline uint32_t CheckItemFlag_14024EDD0(Unit_14024EDD0* pItem, uint32_t dwFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}

Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int dwClassId);   // 0x0000000140214DE0

// True for an item whose record has flag 2, with unit flag 2, in mode 3 and item-data flag 0x10.
// 0x000000014024EDD0
bool sub_000000014024EDD0(Unit_14024EDD0* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return false;

    Record_140214DE0* pItemsTxtRecord = sub_0000000140214DE0(pItem->nVersion, pItem->dwClassId);
    D2_ASSERT(pItemsTxtRecord);
    if ((pItemsTxtRecord->nFlags & 2) && (pItem->nFlags124 & 2) && pItem->dwAnimMode == 3
        && CheckItemFlag_14024EDD0(pItem, 0x10))
        return true;
    return false;
}
