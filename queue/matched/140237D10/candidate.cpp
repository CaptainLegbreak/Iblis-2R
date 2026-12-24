#include "D2Assert.h"

struct Link_140237D10
{
    int n00;                                // 0x00
    char aUnk04[0x08 - 0x04];
    int n08;                                // 0x08
};

struct Data_140237D10
{
    char aUnk00[0x70];
    Link_140237D10* pLink;                  // 0x70
    int n78;                                // 0x78
    int n7C;                                // 0x7C
};

struct Unit_140237D10
{
    unsigned int dwUnitType;                // 0x00
    char aUnk04[0x38 - 0x04];
    Data_140237D10* pData;                  // 0x38
};

// Stores pLink in the unit's data and copies its two values beside it; the unit must exist and be of type 0, 1 or 3.
// 0x0000000140237D10
void sub_0000000140237D10(Unit_140237D10* pUnit, Link_140237D10* pLink)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType < 4 && pUnit->dwUnitType != 2);

    Data_140237D10* pData = pUnit->pData;
    pData->pLink = pLink;
    if (pLink)
    {
        pData->n78 = pLink->n00;
        pData->n7C = pLink->n08;
    }
}
