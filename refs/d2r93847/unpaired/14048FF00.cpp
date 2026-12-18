#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc
{
    char pad0x00[0xD8];
    D2GameStrc* pGame;   // +0xD8
};

// 0x000000014048FF00
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit)
{
#line 2520 "D2Game\\src\\Unit\\SUnit.cpp"
    D2_ASSERT(pUnit);
    return pUnit->pGame;
}
