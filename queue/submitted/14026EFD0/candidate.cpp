#include "D2Assert.h"

struct Record_14025BCE0
{
    char aUnk00[0x80];
    int nValueA;                            // 0x80
    int nValueB;                            // 0x84
};

struct Unit_14026EFD0
{
    unsigned int dwUnitType;                // 0x00
    unsigned int dwClassId;                 // 0x04
    char aUnk08[0x1BD - 0x08];
    unsigned char nTableVersion;            // 0x1BD
};

Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int dwClassId);   // 0x000000014025BCE0

// Returns the item's record value at +0x84, or the one at +0x80 when that is zero; the unit must be an item.
// 0x000000014026EFD0
int sub_000000014026EFD0(Unit_14026EFD0* pItem)
{
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->dwUnitType == 4);
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->nTableVersion, pItem->dwClassId);
    if (pRecord->nValueB)
        return pRecord->nValueB;
    return pRecord->nValueA;
}
