#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2UnitStrc
{
    int dwUnitType;                          // 0x00
    uint32_t dwClassId;                     // 0x04
};

struct D2ItemsTxt
{
    char unk0x00[0xE4];
    uint8_t nFlags;                         // 0xE4
};

struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0

// 0x00000001400EAE90
int sub_00000001400EAE90(uint8_t nVersion, D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;

    D2ItemsTxt* pItemsTxtRecord = ((D2ItemsTxt*)sub_0000000140214DE0(nVersion, pItem->dwClassId));
    D2_ASSERT(pItemsTxtRecord);
    if (pItemsTxtRecord->nFlags & 2)
        return 1;
    return 0;
}
