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

struct Record_14025BCE0;
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0

// 0x0000000140109FA0
int sub_0000000140109FA0(uint8_t nVersion, D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;

    D2ItemsTxt* pItemsTxtRecord = ((D2ItemsTxt*)sub_000000014025BCE0(nVersion, pItem->dwClassId));
    D2_ASSERT(pItemsTxtRecord);
    if (pItemsTxtRecord->nFlags & 2)
        return 1;
    return 0;
}
