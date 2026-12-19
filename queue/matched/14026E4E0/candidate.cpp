#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct Record_14025BCE0
{
    char unk0x00[0x80];
    int nValueA;                            // 0x80
    char unk0x84[0x90 - 0x84];
    int n90;                                // 0x90
    char unk0x94[0x1C0 - 0x94];
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    char unk0x08[0x1BD - 0x08];
    uint8_t tableIndex;                     // 0x1BD
};

Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0

// Returns the item's record value at 0x90, or the one at 0x80 when that is zero. Asserts on a
// missing item, a unit that is not an item, or a missing record.
// 0x000000014026E4E0
int sub_000000014026E4E0(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->dwUnitType == 4);
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
    D2_ASSERT(pRecord);
    int nValue = pRecord->n90;
    if (!nValue)
        nValue = pRecord->nValueA;
    return nValue;
}
