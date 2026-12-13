#include "D2Assert.h"

struct Flags_140408BE0
{
    char pad00[0x10];
    unsigned char nFlags;                   // 0x10
};

struct Context_140408BE0
{
    Flags_140408BE0* pFlags;                       // 0x00
};

// 0x0000000140408BE0
bool sub_0000000140408BE0(void* pGame, short nType, void* pUnit, Context_140408BE0* pContext)
{
    if (nType != 0xC9)
        return false;

    D2_ASSERT(pContext);

    if (pContext->pFlags->nFlags & 1)
        return false;

    return true;
}
