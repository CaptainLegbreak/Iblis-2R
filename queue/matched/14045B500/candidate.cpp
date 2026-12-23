#include "D2Assert.h"

struct D2GameStrc;
struct Unit_14045B500
{
    char pad0[0xD8];
    D2GameStrc* pGame;   // 0xD8
};

void sub_0000000140379F40(Unit_14045B500* pUnit, int n2, int n3);   // 0x0000000140379F40
struct D2UnitStrc;
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
void sub_00000001404369E0(D2GameStrc* pGame, Unit_14045B500* pUnit);   // 0x00000001404369E0

// Runs the two updates on the unit with the given value, then hands the unit to its game.
// 0x000000014045B500
void sub_000000014045B500(void* pUnused, Unit_14045B500* pUnit, int nValue)
{
    sub_0000000140379F40(pUnit, 0, 1);
    sub_000000014029D1C0((D2UnitStrc*)pUnit, nValue, 0);
    D2_ASSERT(pUnit);
    sub_00000001404369E0(pUnit->pGame, pUnit);
}
