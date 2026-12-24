#include "D2Assert.h"

struct Data_1403B6FF0
{
    char aPad00[0x1A];
    unsigned char nFlags;   // 0x1A
};

struct Unit_1403B6FF0
{
    Data_1403B6FF0* pData;  // 0x00
};

// True when the id is one of the listed kinds and the unit's data has flag 2 at +0x1A.
// 0x00000001403B6FF0
bool sub_00000001403B6FF0(void* pGame, unsigned short nId, void* pUnused, Unit_1403B6FF0* pUnit)
{
    unsigned short nOffset = nId - 0xAF;
    if (!(nOffset <= 0x23 && (0x80F00000Full & (1ull << nOffset))) && nId != 0xF4)
        return false;
    D2_ASSERT(pUnit);
    if (!(pUnit->pData->nFlags & 2))
        return false;
    return true;
}
