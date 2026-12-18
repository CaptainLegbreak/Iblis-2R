// 0x00000001405D79A0  Source/D2Game/Ai/AiPet.cpp
// D2R-only (pet AI). Moves a pet to a unit, running or walking (step flags 4), trying four path setups in turn:
// path type 0 with no distance, then type 0, 15 and 1 at distance 100. The first that starts updates the pet's AI
// state (0x1405D74B0). The move is an inline helper of the file (like 0x1405D73F0, asserting both units).
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;

void sub_00000001404A6D00_ResetPath(D2UnitStrc* pUnit);   // 0x00000001404A6D00
void sub_00000001404A7270_SetVelocity(D2UnitStrc* pUnit, int nPathType, int nVelocityBonus, unsigned char nDistance);   // 0x00000001404A7270
int AITACTICS_RunToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags);   // 0x00000001404A7510
int AITACTICS_WalkToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags);   // 0x00000001404A8740
void sub_00000001405D74B0_OnWander(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001405D74B0

inline bool AIPET_MoveToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMoveMode, int nVelocityBonus, unsigned char nDistance, int nPathType)
{
#line 556 "D2Game\\src\\Ai\\AiPet.cpp"
    D2_ASSERT(pUnit && pTarget);

    sub_00000001404A6D00_ResetPath(pUnit);
    sub_00000001404A7270_SetVelocity(pUnit, nPathType, nVelocityBonus, nDistance);
    int nResult;
    if (nMoveMode == 1)
    {
        nResult = AITACTICS_RunToTargetUnitWithFlags(pGame, pUnit, pTarget, 4);
    }
    else
    {
        nResult = AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 4);
    }

    if (nResult)
    {
        sub_00000001405D74B0_OnWander(pGame, pUnit);
        return true;
    }

    return false;
}

// 0x00000001405D79A0
bool sub_00000001405D79A0_MoveToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMoveMode)
{
    if (AIPET_MoveToUnit(pGame, pUnit, pTarget, nMoveMode, 0, 0, 0))
    {
        return true;
    }
    if (AIPET_MoveToUnit(pGame, pUnit, pTarget, nMoveMode, 0, 100, 0))
    {
        return true;
    }
    if (AIPET_MoveToUnit(pGame, pUnit, pTarget, nMoveMode, 0, 100, 15))
    {
        return true;
    }
    return AIPET_MoveToUnit(pGame, pUnit, pTarget, nMoveMode, 0, 100, 1);
}
