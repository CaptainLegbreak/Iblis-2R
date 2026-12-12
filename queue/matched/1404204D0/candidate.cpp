#include "D2Assert.h"

struct Flags_1404204D0
{
    unsigned char nFlags;                   // 0x00
};

struct Context_1404204D0
{
    Flags_1404204D0* pFlags;                // 0x00
};

// 0x00000001404204D0
bool sub_00000001404204D0(void* pGame, short nType, void* pUnit, Context_1404204D0* pContext)
{
    if (nType != 0x9B)
        return false;

    D2_ASSERT(pContext);

    if (pContext->pFlags->nFlags & 1)
        return false;

    return true;
}
