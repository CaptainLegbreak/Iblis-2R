#include "D2Assert.h"

struct Game;
struct Unit {
    unsigned char reserved[292];
    unsigned int flags;
};
void sub_0000000140378920(Game*, Unit*, int); // 0x140378920
void sub_000000014027EC60(Unit* pUnit, Unit* pTarget); // 0x14027EC60
void sub_0000000140377FF0(Unit* pUnit);   // 0x0000000140377FF0
void sub_00000001403790D0(Game* game, Unit* unit);   // 0x00000001403790D0
void sub_0000000140379150(Game* pGame, Unit* pUnit);   // 0x0000000140379150
int sub_00000001403B2650(Game*, Unit*); // 0x1403B2650

// Sets the unit's mode with a target unit, clears its 0x40 flag and finishes the mode change.
// 0x0000000140383390
int sub_0000000140383390(Game* game, Unit* unit, int nMode, Unit* target)
{
    sub_0000000140378920(game, unit, nMode);
    D2_ASSERT(target);
    sub_000000014027EC60(unit, target);
    sub_0000000140377FF0(unit);
    sub_00000001403790D0(game, unit);
    sub_0000000140379150(game, unit);
    if (unit)
        unit->flags &= ~0x40u;
    return sub_00000001403B2650(game, unit);
}
