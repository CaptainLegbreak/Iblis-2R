#include "D2Assert.h"
struct Game;
struct D2GameStrc;
struct D2UnitStrc;
struct Unit;
struct Path
{
    char pad000[0x34];
    int n34;                              // 0x034
    char pad038[0x70 - 0x38];
    Unit* target;                           // 0x070
    int targetType;                         // 0x078
    int targetId;                           // 0x07C
    char pad080[0x381 - 0x80];
    unsigned char retry;                  // 0x381
};
struct Unit
{
    int type;                               // 0x00
    int classId;                            // 0x04
    int id;                                 // 0x08
    int mode;                               // 0x0C
    char pad10[0x28];
    Path* path;                             // 0x38
};
int sub_000000014023D980(D2UnitStrc* pPlayer, D2UnitStrc* pUnit);   // 0x000000014023D980
int sub_000000014023C940(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014023C940
int UNITS_IsInMeleeRange(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x000000014023C6E0
void sub_0000000140334610(D2GameStrc*, D2UnitStrc*, int, int, int);   // 0x0000000140334610
// iblis: differs the callers pass two more zeros for the place, which this start function does not look at
void sub_0000000140225F60(Path*);   // 0x0000000140225F60
void sub_00000001403346E0(Game*, Unit*, int);   // 0x00000001403346E0
inline D2UnitStrc* Cast(Unit* p) { return reinterpret_cast<D2UnitStrc*>(p); }

inline int Reach(D2UnitStrc* a, D2UnitStrc* b, int n, int* p) { return UNITS_IsInMeleeRange(a, b, n, p); }
inline int IsNear2(D2UnitStrc* a, D2UnitStrc* b) { return Reach(a, b, sub_000000014023C940(a, b), nullptr); }
// Has a player walk or run to a unit, or stand still when it's within reach already.
// 0x0000000140334950
void sub_0000000140334950(Game* pGame, Unit* pUnit, int nMode, Unit* pTarget)
{
    D2_ASSERT(pGame);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->type != 5);
    Path* pPath = pUnit->path;
    if (nMode == 0x13 && pUnit->mode == nMode)
        return;
    if (sub_000000014023D980(Cast(pUnit), Cast(pTarget)) && IsNear2(Cast(pUnit), Cast(pTarget)))
    {
        sub_0000000140334610(reinterpret_cast<D2GameStrc*>(pGame), Cast(pUnit), 1, 0, 0);
        pPath->retry = 0;
        pPath->n34 = 0;
        return;
    }
    pPath->target = pTarget;
    if (pTarget)
    {
        pPath->targetType = pTarget->type;
        pPath->targetId = pTarget->id;
    }
    sub_0000000140225F60(pPath);
    sub_00000001403346E0(pGame, pUnit, nMode);
}
