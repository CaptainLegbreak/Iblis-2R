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

struct ItemsTxt_140227820
{
    char unk0x00[0x12E];
    short n12E;                             // 0x12E
};

ItemsTxt_140227820* sub_0000000140214DE0(uint8_t nVersion, int nItemId); // 0x0000000140214DE0
// iblis: differs the recovered declaration uses the verified items record type

// 0x0000000140227820
int sub_0000000140227820(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem);
    if (pItem->dwUnitType != 4)
        return 0;
    ItemsTxt_140227820* pRecord = sub_0000000140214DE0(pItem->tableIndex, pItem->dwClassId);
    if (!pRecord)
        return -1;
    return pRecord->n12E;
}
