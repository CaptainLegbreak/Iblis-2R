#include "D2Assert.h"

struct Data_14040F5F0
{
    char aPad00[0x1A];
    unsigned char nFlags;   // 0x1A
};

struct Unit_14040F5F0
{
    Data_14040F5F0* pData;  // 0x00
};

// True when the id is one of the listed kinds and the unit's data has flag 2 at +0x1A.
// 0x000000014040F5F0
bool sub_000000014040F5F0(void* pGame, unsigned short nId, void* pUnused, Unit_14040F5F0* pUnit)
{
    unsigned short nOffset = nId - 0xAF;
    if (!(nOffset <= 0x23 && (0x80F00000Full & (1ull << nOffset))) && nId != 0xF4)
        return false;
    D2_ASSERT(pUnit);
    if (!(pUnit->pData->nFlags & 2))
        return false;
    return true;
}
