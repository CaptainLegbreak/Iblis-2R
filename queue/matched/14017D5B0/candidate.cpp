#include <cstdint>

#include "D2Assert.h"

struct Inner_14017D5B0
{
    char aUnk00[0x20];
    int n20;                                // 0x20
};

struct Data_14017D5B0
{
    char aUnk00[0x18];
    Inner_14017D5B0* pInner;                // 0x18
};

struct Unit_14017D5B0
{
    char aUnk000[0x100];
    Data_14017D5B0* pData;                  // 0x100
    char aUnk108[0x1BD - 0x108];
    unsigned char nTableVersion;            // 0x1BD
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390

// Looks up record nId for the unit's table version; when it exists, clears the counter in the unit's data and returns 1.
// 0x000000014017D5B0
int sub_000000014017D5B0(Unit_14017D5B0* pUnit, int nId)
{
    if (!((void*)sub_0000000140067390(pUnit ? pUnit->nTableVersion : 0, nId)))
        return 0;

    D2_ASSERT(pUnit);

    Data_14017D5B0* pData = pUnit->pData;
    if (!pData || !pData->pInner)
        return 0;

    pData->pInner->n20 = 0;
    return 1;
}
