// 0x0000000140586900  D2Game\src\Skills\SkillEMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo129_ImpTeleport (1.14d 0x005D1AB0) with SKILLS_AttachImpToMonster and
// SKILLS_DetachImpFromMonster inlined: an imp teleports onto a siege beast or barricade tower and rides it, or jumps
// off again. D2R reads monster base ids through MonStats, sets the target flags through setters and asserts the unit.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2SkillsTxt
{
    char _unk0x00[0xA0];
    short nAuraSourceState;                          // +0xA0
};

struct D2DataTables
{
    char _unk0x000[0x298];
    unsigned long long nStates;                      // +0x298
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
int SUNIT_TeleportUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int a6, int a7);   // 0x0000000140491CA0
int sub_00000001401A2D90(D2UnitStrc* pUnit);   // 0x00000001401A2D90
short sub_0000000140105470(unsigned char nDataSet, int nMonsterId);   // 0x0000000140105470
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void sub_000000014034EF50(D2UnitStrc* pUnit, D2UnitStrc* pOwner);   // 0x000000014034EF50
int sub_000000014034A220(D2UnitStrc* pUnit);   // 0x000000014034A220
void sub_000000014044DB20(D2GameStrc* pGame, D2UnitStrc* pVictim, D2UnitStrc* pKiller, int bFlag);   // 0x000000014044DB20
void UNITS_SetUnitFlag04(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DB10
void sub_000000014034E5A0(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E5A0
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EE20
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890
void* sub_000000014048B760(void* pArg1, void* pArg2, void* pArg3, int nArg5, int nArg6, int nArg7);   // 0x000000014048B760
void* sub_0000000140417910(D2UnitStrc* pUnit);   // 0x0000000140417910
void sub_00000001404A2690(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pAiControl, int nSpecialState);   // 0x00000001404A2690
// iblis: differs the AI control comes straight from sub_0000000140417910 (void*); the verified callers name it D2AiThink11DataStrc*
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int sub_000000014057D6D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014057D6D0

template <class T, class U>
static __forceinline T NarrowCount(U nValue)
{
    const T nNarrowValue = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nNarrowValue) == nValue && nNarrowValue >= 0);
    return nNarrowValue;
}

static __forceinline int GetStatesTxtCount(unsigned char nDataSet)
{
    return NarrowCount<int>(DATATBLS_GetDataTables(nDataSet)->nStates);
}

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

static __forceinline short MONSTERS_GetBaseId(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    return sub_0000000140105470(pGame->nDataSet, sub_00000001401A2D90(pUnit));
}

static __forceinline void SKILLS_AttachImpToMonster(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nSkillLevel, int nCastId)
{
    if (!pUnit)
    {
#line 346 "D2Game\\src\\Skills\\SkillEMonst.cpp"
        D2_ASSERT(pUnit);
        return;
    }
    if (!pTarget || MONSTERS_GetBaseId(pGame, pUnit) != 492)
        return;

    switch (MONSTERS_GetBaseId(pGame, pTarget))
    {
    case 435:
    case 441:
        STATES_ToggleState(pUnit, 143, 1);
        sub_000000014034EF50(pUnit, pTarget);
        sub_000000014034EF50(pTarget, pUnit);
        EVENT_DeleteEvent(pGame, pUnit, 5, nSkillId);
        sub_000000014048B760(pGame, pUnit, (void*)5, nSkillId, nSkillLevel, nCastId);
        UNITS_SetUnitFlag04(pUnit, 0);
        sub_000000014034E5A0(pUnit, 0);
        sub_000000014034EE20(pUnit, 0);
        sub_00000001404A2690(pGame, pUnit, sub_0000000140417910(pUnit), 16);
        break;
    }
}

static __forceinline void SKILLS_DetachImpFromMonster(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOwner, int nSkillId)
{
    if (!pUnit)
    {
#line 388 "D2Game\\src\\Skills\\SkillEMonst.cpp"
        D2_ASSERT(pUnit);
        return;
    }
    if (!pOwner || MONSTERS_GetBaseId(pGame, pUnit) != 492)
        return;

    switch (MONSTERS_GetBaseId(pGame, pOwner))
    {
    case 435:
    case 441:
        STATES_ToggleState(pUnit, 143, 0);
        sub_000000014034EF50(pUnit, nullptr);
        sub_000000014034EF50(pOwner, nullptr);
        if (sub_000000014034A220(pUnit) < 10)
        {
            sub_000000014044DB20(pGame, pUnit, nullptr, 1);
        }
        else
        {
            UNITS_SetUnitFlag04(pUnit, 1);
            sub_000000014034E5A0(pUnit, 1);
            sub_000000014034EE20(pUnit, 1);
            EVENT_DeleteEvent(pGame, pUnit, 5, nSkillId);
            sub_00000001404A2690(pGame, pUnit, sub_0000000140417910(pUnit), 0);
        }
        break;
    }
}

// 0x0000000140586900
int sub_0000000140586900(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    if (pSkillsTxtRecord->nAuraSourceState < 0 || pSkillsTxtRecord->nAuraSourceState >= GetStatesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pUnit);
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (pOwner)
    {
        int nTargetX;
        int nTargetY;
        D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nTargetX, &nTargetY);
        SUNIT_TeleportUnit(pGame, pUnit, nullptr, nTargetX, nTargetY, 0, 0);
        SKILLS_DetachImpFromMonster(pGame, pUnit, pOwner, nSkillId);
    }
    else
    {
        if (!pTarget)
        {
            return sub_000000014057D6D0(pGame, pUnit, nSkillId, nSkillLevel);
        }

        if (SUNIT_GetOwner(pGame, pTarget) || sub_000000014034C2C0(pTarget))
        {
            return 0;
        }

        const int nY = UNITS_GetClientY(pTarget);
        const int nX = UNITS_GetClientX(pTarget);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTarget);
        if (!SUNIT_TeleportUnit(pGame, pUnit, pRoom, nX, nY, 1, 0))
        {
            return 0;
        }

        SKILLS_AttachImpToMonster(pGame, pUnit, pTarget, nSkillId, nSkillLevel, GetUnitCastId(pUnit));
    }
    return 1;
}
