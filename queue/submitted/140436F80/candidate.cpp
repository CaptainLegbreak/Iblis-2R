#include "D2Assert.h"

struct Flags_140436F80
{
    char pad00[0x20];
    unsigned char nFlags;                   // 0x20
};

struct Context_140436F80
{
    Flags_140436F80* pFlags;                       // 0x00
};

// 0x0000000140436F80
bool sub_0000000140436F80(void* pGame, short nType, void* pUnit, Context_140436F80* pContext)
{
    if (nType != 0xFD)
        return false;

    D2_ASSERT(pContext);

    if (pContext->pFlags->nFlags & 1)
        return false;

    return true;
}
