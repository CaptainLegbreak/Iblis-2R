// 0x0000000140457C70  Source/D2Game/Missiles/MissMode.cpp
// A unit-find callback D2R added: accepts a player, or a monster of alignment 2, when the search's own test
// (0x140467AA0) does.
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;

struct D2MissileFindArgStrc
{
    void* p00;                                       // +0x00
    void* p08;                                       // +0x08
    void* p10;                                       // +0x10
    void* p18;                                       // +0x18
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x00000001402F4190
int sub_0000000140467AA0(void* p00, void* p08, void* p10, D2UnitStrc* pUnit, void* p18);   // 0x0000000140467AA0

inline int IsPlayerOrGoodMonster(D2UnitStrc* pUnit)
{
    const int nType = UNITS_GetUnitType(pUnit);
    return nType == 0 || (nType == 1 && STATLIST_GetUnitAlignment(pUnit) == 2);
}

// 0x0000000140457C70
int sub_0000000140457C70(D2GameStrc* pGame, D2UnitStrc* pUnit, D2MissileFindArgStrc* pArgs)
{
#line 298 "D2Game\\src\\Missiles\\MissMode.cpp"
    D2_ASSERT(pArgs && pArgs->p18);
    if (pArgs && pArgs->p18 && IsPlayerOrGoodMonster(pUnit) && sub_0000000140467AA0(pArgs->p00, pArgs->p08, pArgs->p10, pUnit, pArgs->p18))
    {
        return 1;
    }

    return 0;
}
