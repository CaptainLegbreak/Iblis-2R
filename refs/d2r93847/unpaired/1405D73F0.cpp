// 0x00000001405D73F0  Source/D2Game/Ai/AiPet.cpp
// D2R-only (pet AI). Sends a pet wandering around a point: resets its path, sets the path type and velocity, then
// starts the wander; on success the pet's AI state is updated.
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;

void sub_00000001404A6D00_ResetPath(D2UnitStrc* pUnit);   // 0x00000001404A6D00
void sub_00000001404A7270_SetVelocity(D2UnitStrc* pUnit, int nPathType, int nVelocityBonus, unsigned char nDistance);   // 0x00000001404A7270
int sub_00000001404A7650_WanderAroundPoint(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, unsigned char bRun, int nRange, short nSteps);   // 0x00000001404A7650
void sub_00000001405D74B0_OnWander(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001405D74B0

// 0x00000001405D73F0
bool sub_00000001405D73F0_WanderAroundPoint(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, unsigned char bRun,
                                            int nVelocityBonus, unsigned char nDistance, int nPathType)
{
#line 516 "D2Game\\src\\Ai\\AiPet.cpp"
    D2_ASSERT(pUnit);

    sub_00000001404A6D00_ResetPath(pUnit);
    sub_00000001404A7270_SetVelocity(pUnit, nPathType, nVelocityBonus, nDistance);
    if (sub_00000001404A7650_WanderAroundPoint(pGame, pUnit, nX, nY, bRun, nRange, 4))
    {
        sub_00000001405D74B0_OnWander(pGame, pUnit);
        return true;
    }

    return false;
}
