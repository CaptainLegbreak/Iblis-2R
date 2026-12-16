#include "D2Assert.h"

struct Link_14027EC60
{
    int n00;                                // 0x00
    char aUnk04[0x08 - 0x04];
    int n08;                                // 0x08
};

struct Data_14027EC60
{
    char aUnk00[0x70];
    Link_14027EC60* pLink;                  // 0x70
    int n78;                                // 0x78
    int n7C;                                // 0x7C
};

struct Unit_14027EC60
{
    unsigned int dwUnitType;                // 0x00
    char aUnk04[0x38 - 0x04];
    Data_14027EC60* pData;                  // 0x38
};

// Stores pLink in the unit's data and copies its two values beside it; the unit must exist and be of type 0, 1 or 3.
// 0x000000014027EC60
void sub_000000014027EC60(Unit_14027EC60* pUnit, Link_14027EC60* pLink)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType < 4 && pUnit->dwUnitType != 2);

    Data_14027EC60* pData = pUnit->pData;
    pData->pLink = pLink;
    if (pLink)
    {
        pData->n78 = pLink->n00;
        pData->n7C = pLink->n08;
    }
}
