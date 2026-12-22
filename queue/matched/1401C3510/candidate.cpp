#include <cstdint>

#include "D2Assert.h"

struct Inner_1401C3510
{
    char aUnk00[0x20];
    int n20;                                // 0x20
};

struct Data_1401C3510
{
    char aUnk00[0x18];
    Inner_1401C3510* pInner;                // 0x18
};

struct Unit_1401C3510
{
    char aUnk000[0x100];
    Data_1401C3510* pData;                  // 0x100
    char aUnk108[0x1BD - 0x108];
    unsigned char nTableVersion;            // 0x1BD
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90

// Looks up record nId for the unit's table version; when it exists, clears the counter in the unit's data and returns 1.
// 0x00000001401C3510
int sub_00000001401C3510(Unit_1401C3510* pUnit, int nId)
{
    if (!((void*)sub_000000014006CD90(pUnit ? pUnit->nTableVersion : 0, nId)))
        return 0;

    D2_ASSERT(pUnit);

    Data_1401C3510* pData = pUnit->pData;
    if (!pData || !pData->pInner)
        return 0;

    pData->pInner->n20 = 0;
    return 1;
}
