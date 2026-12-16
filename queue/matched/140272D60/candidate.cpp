#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_14025BCE0
{
    char data[0x1C0];
};

struct Item_140272D60
{
    int nUnitType;                 // 0x00
    int nClassId;                  // 0x04
    unsigned char pad08[0x1B5];
    unsigned char nVersion;        // 0x1BD
};

Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0

// Returns the byte at 0x14E of the item's items.txt record.
// 0x0000000140272D60
unsigned char sub_0000000140272D60(Item_140272D60* pItem)
{
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->nUnitType == 4);
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->nVersion, pItem->nClassId);
    D2_ASSERT(pRecord);
    return pRecord->data[0x14E];
}
