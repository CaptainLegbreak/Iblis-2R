#include "D2Assert.h"

struct D2GameStrc;
struct Unit_14040FD30
{
    char pad0[0xD8];
    D2GameStrc* pGame;   // 0xD8
};

void sub_000000014032E850(Unit_14040FD30* pUnit, int n2, int n3);   // 0x000000014032E850
struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
void sub_00000001403EAD50(D2GameStrc* pGame, Unit_14040FD30* pUnit);   // 0x00000001403EAD50

// Runs the two updates on the unit with the given value, then hands the unit to its game.
// 0x000000014040FD30
void sub_000000014040FD30(void* pUnused, Unit_14040FD30* pUnit, int nValue)
{
    sub_000000014032E850(pUnit, 0, 1);
    sub_00000001402554A0((D2UnitStrc*)pUnit, nValue, 0);
    D2_ASSERT(pUnit);
    sub_00000001403EAD50(pUnit->pGame, pUnit);
}
