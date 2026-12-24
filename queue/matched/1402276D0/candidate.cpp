#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_140214DE0
{
    char data[0x1C0];
};

struct Item_1402276D0
{
    int nUnitType;                 // 0x00
    int nClassId;                  // 0x04
    unsigned char pad08[0x1B5];
    unsigned char nVersion;        // 0x1BD
};

Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0

// Returns the byte at 0x124 of the item's items.txt record.
// 0x00000001402276D0
unsigned char sub_00000001402276D0(Item_1402276D0* pItem)
{
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->nUnitType == 4);
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nVersion, pItem->nClassId);
    D2_ASSERT(pRecord);
    return pRecord->data[0x124];
}
