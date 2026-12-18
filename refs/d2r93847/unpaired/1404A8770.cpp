// 0x00000001404A8770  Source/D2Game/Ai/AiTactics.cpp
// iblis: std:c++17
// D2R-only (AI tactics): moves a monster to a target: sets mode 13 on its +0x38 object (0x1404473F0, from its monster
// data through CmnAccess.h's checked accessors, asserts at lines 312 and 319), then paths to the target (0x1404A8A10,
// path type 2, flag 1, the given step count).
#include "D2Assert.h"

struct D2AiParamStrc;

struct D2MonsterDataStrc
{
    char _unk0x00[0x38];
    D2AiParamStrc* pAiParam;                         // +0x38
};

struct D2GameStrc;

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    int dwClassId;                                   // +0x04
    char _unk0x08[0x8];
    D2MonsterDataStrc* pMonsterData;                 // +0x10
};

int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
void sub_00000001404473F0(D2AiParamStrc* pAiParam, int nMode, int nArg, unsigned char nFlag);   // 0x00000001404473F0
int sub_00000001404A8A10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nX, int nY, unsigned char nFlags, unsigned short nSteps);   // 0x00000001404A8A10

inline D2AiParamStrc* MONSTER_GetAiParam(D2UnitStrc* pUnit)
{
#line 312 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 1);
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
    {
#line 319 "D2Common\\include\\D2Common\\CmnAccess.h"
        D2_ASSERT(pUnit->pMonsterData);
        if (!pUnit->pMonsterData)
        {
            return nullptr;
        }

        return pUnit->pMonsterData->pAiParam;
    }

    return nullptr;
}

// 0x00000001404A8770
int sub_00000001404A8770(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nSteps)
{
    sub_00000001404473F0(MONSTER_GetAiParam(pUnit), 13, 0, 0);
    return sub_00000001404A8A10(pGame, pUnit, pTarget, 2, 0, 0, 1, nSteps);
}
