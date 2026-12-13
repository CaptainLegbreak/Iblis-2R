#include "D2Assert.h"

struct Flags_1404316C0
{
    char pad00[0x30];
    unsigned char nFlags;                   // 0x30
};

struct Context_1404316C0
{
    Flags_1404316C0* pFlags;                       // 0x00
};

// 0x00000001404316C0
bool sub_00000001404316C0(void* pGame, short nType, void* pUnit, Context_1404316C0* pContext)
{
    if (nType != 0x16F)
        return false;

    D2_ASSERT(pContext);

    if (pContext->pFlags->nFlags & 1)
        return false;

    return true;
}
