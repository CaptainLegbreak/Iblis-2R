#include "D2Assert.h"

struct Flags_1403E5680
{
    char pad00[0x30];
    unsigned char nFlags;                   // 0x30
};

struct Context_1403E5680
{
    Flags_1403E5680* pFlags;                       // 0x00
};

// 0x00000001403E5680
bool sub_00000001403E5680(void* pGame, short nType, void* pUnit, Context_1403E5680* pContext)
{
    if (nType != 0x16F)
        return false;

    D2_ASSERT(pContext);

    if (pContext->pFlags->nFlags & 1)
        return false;

    return true;
}
