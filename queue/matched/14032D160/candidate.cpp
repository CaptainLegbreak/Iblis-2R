// Checks a unit's target, then a test on the unit (distance 1.0, flag set); when the unit is in a state that needs it,
// its path is rebuilt. Returns 1 when the test passed, otherwise 2.
#include "D2Assert.h"
struct D2UnitStrc;
struct D2GameStrc;
struct D2UnitStrc { int type, id, guid, mode; };

void sub_000000014032D070(D2GameStrc* game, D2UnitStrc* unit); // 0x000000014032D070
int sub_00000001402462A0(D2UnitStrc* unit, float fDistance, bool bFlag); // 0x00000001402462A0
unsigned int sub_0000000140238530(D2UnitStrc* unit); // 0x0000000140238530
struct D2ActiveRoomStrc;
void sub_000000014032A7F0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom);   // 0x000000014032A7F0

// 0x000000014032D160
int sub_000000014032D160(D2GameStrc* game, D2UnitStrc* unit)
{
    D2_ASSERT(game);
    D2_ASSERT(unit);
    D2_ASSERT(unit->type != 5);
    sub_000000014032D070(game, unit);
    int nResult = sub_00000001402462A0(unit, 1.0f, true) ? 1 : 2;
    if (sub_0000000140238530(unit))
        sub_000000014032A7F0(game, unit, 0);
    return nResult;
}
