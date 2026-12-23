// Checks a unit's target, then a test on the unit (distance 1.0, flag set); when the unit is in a state that needs it,
// its path is rebuilt. Returns 1 when the test passed, otherwise 2.
#include "D2Assert.h"
struct D2UnitStrc;
struct D2GameStrc;
struct D2UnitStrc { int type, id, guid, mode; };

void sub_0000000140378760(D2GameStrc* game, D2UnitStrc* unit); // 0x0000000140378760
int sub_000000014028D2D0(D2UnitStrc* unit, float fDistance, bool bFlag); // 0x000000014028D2D0
unsigned int sub_000000014027F4D0(D2UnitStrc* unit); // 0x000000014027F4D0
struct D2ActiveRoomStrc;
void sub_0000000140375C40(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom);   // 0x0000000140375C40

// 0x0000000140378850
int sub_0000000140378850(D2GameStrc* game, D2UnitStrc* unit)
{
    D2_ASSERT(game);
    D2_ASSERT(unit);
    D2_ASSERT(unit->type != 5);
    sub_0000000140378760(game, unit);
    int nResult = sub_000000014028D2D0(unit, 1.0f, true) ? 1 : 2;
    if (sub_000000014027F4D0(unit))
        sub_0000000140375C40(game, unit, 0);
    return nResult;
}
