#include "D2Assert.h"

struct Flags_1403C7F00
{
    unsigned char nFlags;                   // 0x00
};

struct Context_1403C7F00
{
    Flags_1403C7F00* pFlags;                // 0x00
};

// 0x00000001403C7F00
bool sub_00000001403C7F00(void* pGame, short nType, void* pUnit, Context_1403C7F00* pContext)
{
    if (nType != 0x9B)
        return false;

    D2_ASSERT(pContext);

    if (pContext->pFlags->nFlags & 1)
        return false;

    return true;
}
