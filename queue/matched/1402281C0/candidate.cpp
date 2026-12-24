#include "D2Assert.h"

struct Record_140214DE0
{
    char aUnk00[0x80];
    int nValueA;                            // 0x80
    int nValueB;                            // 0x84
};

struct Unit_1402281C0
{
    unsigned int dwUnitType;                // 0x00
    unsigned int dwClassId;                 // 0x04
    char aUnk08[0x1BD - 0x08];
    unsigned char nTableVersion;            // 0x1BD
};

Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int dwClassId);   // 0x0000000140214DE0

// Returns the item's record value at +0x84, or the one at +0x80 when that is zero; the unit must be an item.
// 0x00000001402281C0
int sub_00000001402281C0(Unit_1402281C0* pItem)
{
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->dwUnitType == 4);
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nTableVersion, pItem->dwClassId);
    if (pRecord->nValueB)
        return pRecord->nValueB;
    return pRecord->nValueA;
}
