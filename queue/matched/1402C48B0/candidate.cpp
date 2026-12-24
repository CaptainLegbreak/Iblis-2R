#include "D2Assert.h"

struct sub_00000001402C48B0_Unit
{
    unsigned char aUnknown00[0xD8];
    void* pData;
};

struct Game;
bool sub_00000001402EE7A0(Game* game);   // 0x00000001402EE7A0

// 0x00000001402C48B0
bool sub_00000001402C48B0(void* pGame, sub_00000001402C48B0_Unit* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->pData != nullptr)
    {
        return sub_00000001402EE7A0((Game*)pUnit->pData);
    }
    return false;
}
