#include "D2Assert.h"
struct Unit;
struct Path { char pad[0x70]; Unit* target; };
struct Unit { int type, classId, unitId; char padC[0x2C]; Path* path; };
struct Game;
void Validate(Game*, Unit*); // 0x000000014032D070
// iblis: differs actual full SUnit.cpp718 two-arg validation; result unused.
int sub_00000001403543E0(Unit* unit, int index, int value); // 0x00000001403543E0

inline Unit* Target(Game* g, Unit* u)
{
    Validate(g, u);
    D2_ASSERT(u);
    D2_ASSERT(u->type != 5);
    Path* path = u->path;
    if (!path)
        return nullptr;
    Unit* target = path->target;
    return target != u ? target : nullptr;
}

// Records the unit's target by kind (player 1, monster 2, missile 4) and id.
// 0x00000001404389F0
void sub_00000001404389F0(Game* g, Unit* u)
{
    Unit* target = Target(g, u);
    if (!target)
        return;
    int kind;
    switch (target->type)
    {
    case 0: kind = 1; break;
    case 1: kind = 2; break;
    case 3: kind = 4; break;
    default: return;
    }
    sub_00000001403543E0(u, kind, target->unitId);
}
