#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    char _unk0x08[0x1B5];
    unsigned char tableIndex;               // 0x1BD
};

struct ItemsTxt_14026E6D0
{
    char unk0x00[0x12E];
    short n12E;                             // 0x12E
};

ItemsTxt_14026E6D0* sub_000000014025BCE0(uint8_t nVersion, int nItemId); // 0x000000014025BCE0
// iblis: differs the recovered declaration uses the verified items record type

// 0x000000014026E6D0
int sub_000000014026E6D0(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem);
    if (pItem->dwUnitType != 4)
        return 0;
    ItemsTxt_14026E6D0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
    if (!pRecord)
        return -1;
    return pRecord->n12E;
}
