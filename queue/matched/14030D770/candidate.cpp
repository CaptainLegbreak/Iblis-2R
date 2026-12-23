#include "D2Assert.h"

struct sub_000000014030D770_Unit
{
    unsigned char aUnknown00[0xD8];
    void* pData;
};

struct Game;
bool sub_0000000140338D90(Game* game);   // 0x0000000140338D90

// 0x000000014030D770
bool sub_000000014030D770(void* pGame, sub_000000014030D770_Unit* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->pData != nullptr)
    {
        return sub_0000000140338D90((Game*)pUnit->pData);
    }
    return false;
}
