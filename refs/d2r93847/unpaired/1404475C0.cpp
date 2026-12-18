// 0x00000001404475C0  Source/D2Game/Monster/MonsterMode.cpp
// Adapted from Iblis-Codex D2GAME_ModeChange (1.14d 0x005A7C20, Source/D2Game/MONSTER/MonsterMode.cpp) and D2MOO
// (MIT): starts a monster's new mode: leaves an uninterruptable state, updates the AI state, points the path at the
// target and updates the path for the mode, runs the mode's start callback (falling back to neutral), then sets up
// the animation, the velocity and the mode's events.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2GameStrc;
struct D2StatListStrc;

struct D2AiParamStrc
{
    char _unk0x00[0x18];
    int nVelocityPercent;                            // +0x18
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x38];
    D2AiParamStrc* pAiParam;                         // +0x38
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    int dwClassId;                                   // +0x04
    int dwUnitId;                                    // +0x08
    int dwAnimMode;                                  // +0x0C
    D2MonsterDataStrc* pMonsterData;                 // +0x10
};

struct D2ModeChangeStrc
{
    int nMode;                                       // +0x00
    D2UnitStrc* pUnit;                               // +0x08
    D2UnitStrc* pTargetUnit;                         // +0x10
    int nX;                                          // +0x18
    int nY;                                          // +0x1C
    unsigned char nDirection;                        // +0x20
    unsigned char nEventFlag;                        // +0x21
    int nVelocityPercent;                            // +0x24
    unsigned char nNewDist;                          // +0x28
};

struct D2MonModeCallbackTableStrc
{
    int(__fastcall* pfnStart)(D2GameStrc* pGame, D2ModeChangeStrc* pModeChange);   // +0x00
    char _unk0x08[0x10];
    int bScheduleEvents;                             // +0x18
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, int bSetUninterruptable);   // 0x000000014048E820
int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0
void sub_00000001403412F0(D2UnitStrc* pUnit);   // 0x00000001403412F0
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int sub_00000001405437B0(D2UnitStrc* pUnit);   // 0x00000001405437B0
void sub_0000000140543900(D2UnitStrc* pUnit, int nAiState);   // 0x0000000140543900
void PATH_SetTargetUnit(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit);   // 0x0000000140342920
void PATH_SetTargetPoint(D2DynamicPathStrc* pPath, int nTargetX, int nTargetY);   // 0x0000000140342A50
void sub_0000000140342990(D2DynamicPathStrc* pPath, int nDistance);   // 0x0000000140342990
void sub_0000000140448690(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiParamStrc* pAiParam, unsigned char nEventFlag, int nVelocityPercent, unsigned char nNewDist);   // 0x0000000140448690
void MONSTERMODE_UpdateModeAttackStats(D2UnitStrc* pUnit, int nMode);   // 0x0000000140588D50
void sub_0000000140499020(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140499020
const D2MonModeCallbackTableStrc* sub_0000000140448400(D2UnitStrc* pUnit, int nMode);   // 0x0000000140448400
// iblis: differs returns the monster mode's callback record for (unit, mode); 0x1404472D0 declared it with one untyped argument
void sub_0000000140448860(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode);   // 0x0000000140448860
struct D2UnitGUIDStrc
{
    int nValue;
};

struct D2SkillStrc;
void sub_000000014034F430(D2UnitStrc* pUnit, D2SkillStrc* pSkill, D2UnitGUIDStrc tOwnerGUID);   // 0x000000014034F430
// iblis: differs the owner GUID is passed as a 4-byte value object (mov r8d,0xFFFFFFFF at each call, not CSE'd)
void sub_0000000140445A80(D2GameStrc* pGame, D2ModeChangeStrc* pModeChange);   // 0x0000000140445A80
void sub_000000014034E7E0(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E7E0
void SUNIT_InitializeAnimation(D2UnitStrc* ptUnit);   // 0x00000001404919C0
D2StatListStrc* sub_00000001402F5810(D2UnitStrc* pUnit, int nFlag);   // 0x00000001402F5810
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2StatListStrc* STATLIST_AllocStatList(unsigned int nFlags, unsigned int dwTimeout, int nUnitType, int nUnitGUID);   // 0x00000001402F7300
void STATLIST_MergeStatLists(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bType);   // 0x00000001402F2CB0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int STATLIST_SetStatValue(unsigned char nDataFlag, D2StatListStrc* pStatList, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F3030
void sub_0000000140350B40(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140350B40
void sub_0000000140498F80(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140498F80
void D2GAME_DeletePlayerPerFrameEvents(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048F820
int sub_0000000140448950(D2UnitStrc* pUnit, int nMode);   // 0x0000000140448950
void sub_0000000140491490(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140491490
void sub_0000000140491240(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140491240
void sub_0000000140342A70(D2DynamicPathStrc* pPath, int nType);   // 0x0000000140342A70
void sub_0000000140342860(D2DynamicPathStrc* pPath, unsigned char nDistance);   // 0x0000000140342860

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

static void MONSTERMODE_SetAiStateForMode(int nMode, D2UnitStrc* pMonster)
{
    const int nAiState = sub_00000001405437B0(pMonster);
    if (nAiState >= 16)
    {
        nMode = nAiState - 16;
    }
    else if (nAiState == 13 && nMode == 3)
    {
        nMode = nAiState;
    }

    sub_0000000140543900(pMonster, nMode);
}

static void MONSTERMODE_SetVelocityPercent(D2UnitStrc* pUnit, D2AiParamStrc* pParam)
{
    const int nVelocityPercent = pParam->nVelocityPercent;
    if (!nVelocityPercent)
    {
        return;
    }

    D2StatListStrc* pStatList = sub_00000001402F5810(pUnit, 0x4000);
    if (!pStatList)
    {
#line 237 "D2Game\\src\\Monster\\MonsterMode.cpp"
        pStatList = STATLIST_AllocStatList(0x4004, 0, 1, UNITS_GetUnitId(pUnit, __FILE__, __LINE__));
        if (!pStatList)
        {
            return;
        }

        STATLIST_MergeStatLists(pUnit, pStatList, 1);
    }

    STATLIST_SetStatValue(UNITS_GetDataSet(pUnit), pStatList, 67, nVelocityPercent, 0);
#line 247 "D2Game\\src\\Monster\\MonsterMode.cpp"
    sub_0000000140350B40(pUnit, __FILE__, __LINE__);
}

// 0x00000001404475C0
int sub_00000001404475C0(D2GameStrc* pGame, D2ModeChangeStrc* pModeChange, int bClearUsedSkill)
{
    D2UnitStrc* pUnit = pModeChange->pUnit;
#line 2063 "D2Game\\src\\Monster\\MonsterMode.cpp"
    D2_ASSERT(UNITS_GetUnitType(pUnit) == 1);
    if (UNITS_GetUnitType(pUnit) != 1)
    {
        return 0;
    }

    D2DynamicPathStrc* pPath = sub_000000014034AE80(pUnit);
    const int nMode = pModeChange->nMode;
    if (STATES_CheckState(pUnit, 54))
    {
        SUNIT_SetUninterruptable(pUnit, 0);
        if (sub_000000014034C2C0(pUnit))
        {
            return 1;
        }
    }

    if (!sub_000000014034C2C0(pUnit))
    {
        sub_00000001403412F0(pUnit);
    }

    const int nAnimMode = UNITS_GetUnitMode(pUnit);
    if (nAnimMode != 1)
    {
        MONSTERMODE_SetAiStateForMode(nAnimMode, pUnit);
    }

    D2AiParamStrc* pAiParam = nullptr;
    if (nMode != 3)
    {
        if (pModeChange->pTargetUnit)
        {
            PATH_SetTargetUnit(pPath, pModeChange->pTargetUnit);
        }
        else
        {
            PATH_SetTargetPoint(pPath, pModeChange->nX, pModeChange->nY);
        }

        sub_0000000140342990(pPath, 20);

        pAiParam = MONSTER_GetAiParam(pUnit);
        sub_0000000140448690(pGame, pUnit, pAiParam, pModeChange->nEventFlag, pModeChange->nVelocityPercent, pModeChange->nNewDist);
        MONSTERMODE_UpdateModeAttackStats(pUnit, nMode);
        sub_0000000140499020(pGame, pUnit);
    }

    const D2MonModeCallbackTableStrc* pTargetRecord = sub_0000000140448400(pUnit, nMode);
    if (!pTargetRecord)
    {
#line 2109 "D2Game\\src\\Monster\\MonsterMode.cpp"
        D2_ASSERT(pTargetRecord);
        sub_0000000140448860(pGame, pUnit, nMode);
        return 0;
    }

#line 2115 "D2Game\\src\\Monster\\MonsterMode.cpp"
    D2_ASSERT(pTargetRecord->pfnStart);
    if (!pTargetRecord->pfnStart)
    {
        sub_0000000140448860(pGame, pUnit, nMode);
        return 0;
    }

    const int nResult = pTargetRecord->pfnStart(pGame, pModeChange);
    if (!nResult)
    {
        sub_000000014034F430(pUnit, nullptr, D2UnitGUIDStrc{ -1 });
        if (nMode != 0 && nMode != 12 && sub_000000014034C2C0(pUnit))
        {
            return 1;
        }

        sub_0000000140445A80(pGame, pModeChange);
    }

    sub_000000014034E7E0(pUnit, 1);
    SUNIT_InitializeAnimation(pUnit);
    if (pAiParam)
    {
        MONSTERMODE_SetVelocityPercent(pUnit, pAiParam);
    }

    sub_0000000140498F80(pGame, pUnit);

    const int nCurrentAnimMode = UNITS_GetUnitMode(pUnit);
    if (bClearUsedSkill && nMode == nCurrentAnimMode)
    {
        sub_000000014034F430(pUnit, nullptr, D2UnitGUIDStrc{ -1 });
    }

    D2GAME_DeletePlayerPerFrameEvents(pGame, pUnit);

    const D2MonModeCallbackTableStrc* pCurrentRecord = sub_0000000140448400(pUnit, nCurrentAnimMode);
    if (!pCurrentRecord)
    {
#line 2159 "D2Game\\src\\Monster\\MonsterMode.cpp"
        D2_ASSERT(pCurrentRecord);
        sub_0000000140448860(pGame, pUnit, nMode);
        return 0;
    }

    if (pCurrentRecord->bScheduleEvents)
    {
        if (sub_0000000140448950(pUnit, nCurrentAnimMode))
        {
            sub_0000000140491490(pGame, pUnit);
        }
        else
        {
            sub_0000000140491240(pGame, pUnit);
        }
    }

    if (nCurrentAnimMode == 3)
    {
        sub_0000000140342A70(pPath, 0);
        sub_0000000140342860(pPath, 0);
    }

    return nResult;
}
