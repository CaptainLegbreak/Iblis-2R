#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_14025BCE0
{
    char data[0x1C0];
};
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0

struct ItemData_140273F30
{
    char _unk00[0x18];
    unsigned int dwFlags;               // 0x18
};

struct Unit_140273F30
{
    int nType;                          // 0x00
    int nClassId;                       // 0x04
    char _unk08[8];
    ItemData_140273F30* pItemData;      // 0x10
    char _unk18[0x1BD - 0x18];
    unsigned char nVersion;             // 0x1BD
};

// The masked flag, not a bool: callers test the and's result.
inline int CheckItemFlag(Unit_140273F30* pItem, unsigned int dwFlag)
{
    if (pItem && pItem->nType == 4 && pItem->pItemData)
        return pItem->pItemData->dwFlags & dwFlag;
    return 0;
}

// Nonzero when the item can be used: not flagged 0x1000, and its items.txt row is not a quest item and not item type 0x27.
// 0x0000000140273F30
int sub_0000000140273F30(Unit_140273F30* pItem)
{
    if (!CheckItemFlag(pItem, 0x1000))
    {
        Record_14025BCE0* pRecord = sub_000000014025BCE0(!pItem ? 0 : pItem->nVersion, !pItem ? 0xFFFFFFFF : pItem->nClassId);
        D2_ASSERT(pRecord);
        return *(unsigned char*)&pRecord->data[0x13A] < 1 && *(short*)&pRecord->data[0x12E] != 0x27;
    }
    return 0;
}
