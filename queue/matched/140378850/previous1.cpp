// Checks a unit's target, then a test on the unit (distance 1.0, flag set); when the unit is in a state that needs it,
// its path is rebuilt. Returns 1 when the test passed, otherwise 2.
#include "D2Assert.h"
struct Unit;
struct Game;
struct Unit { int type, id, guid, mode; };

void sub_0000000140378760(Game* game, Unit* unit); // 0x0000000140378760
int sub_000000014028D2D0(Unit* unit, float fDistance, bool bFlag); // 0x000000014028D2D0
unsigned int sub_000000014027F4D0(Unit* unit); // 0x000000014027F4D0
void sub_0000000140375C40(Game* game, Unit* unit, int nFlags); // 0x0000000140375C40

// 0x0000000140378850
int sub_0000000140378850(Game* game, Unit* unit)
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
