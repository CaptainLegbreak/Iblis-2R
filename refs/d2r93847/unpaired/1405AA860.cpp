// 0x00000001405AA860  Source/D2Game/Ai/AiBaal.cpp
// Adapted from Iblis-Codex AIBAAL_MainSkillHandler (1.14d 0x005FCB60): runs one of Baal's AI commands (walk,
// escape, tentacles, nova, inferno, cold missiles, drain/mana skills, teleport away, clone). D2R reads the record
// through the unit's class id and the data-table set, inlines the client X/Y and takes the difficulty from the
// unit's level settings (0x14048FF40).
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;
struct D2AiControlStrc;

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

struct D2AiCmdStrc
{
    char _unk0x00[0x10];
    int nCmdParam[3];                                // +0x10
};

struct D2MonStatsTxt
{
    char _unk0x000[0x1C4];
    short nSkills[8];                                // +0x1C4
    unsigned char nSkillMode[8];                     // +0x1D4
};

struct D2UnitLevelSettingsStrc
{
    unsigned char nDifficulty = 0;                   // +0x00
    unsigned char nDataSet = 0;                      // +0x01
    int nField04 = 0;                                // +0x04
    unsigned char nField08 = 0;                      // +0x08
};

const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400976E0
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x00000001402F4D20
int sub_00000001402F4E20(D2UnitStrc* pUnit);   // 0x00000001402F4E20
int DRLG_UnitEdgeDistance(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x0000000140324FC0
void sub_000000014033EFB0(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nArg, const char* szFile, int nLine);   // 0x000000014033EFB0
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2UnitLevelSettingsStrc sub_000000014048FF40(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FF40
void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001404A6D10
int sub_00000001404A7BC0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char bMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY, unsigned char nFlag);   // 0x00000001404A7BC0
void sub_00000001404A78E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTarget);   // 0x00000001404A78E0
int sub_00000001404A7F70(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nFlag, int bSteps);   // 0x00000001404A7F70
void sub_00000001404A8320(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nSteps);   // 0x00000001404A8320
int sub_00000001404A86A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSteps, int nRadius);   // 0x00000001404A86A0
int sub_00000001404A8850(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY);   // 0x00000001404A8850
int sub_0000000140509CC0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pSpawnData, int nMonsterId, int* pX, int* pY, int nPlacementArg);   // 0x0000000140509CC0
void sub_00000001405AAE60(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl);   // 0x00000001405AAE60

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

// 0x00000001405AA860
void sub_00000001405AA860(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, D2UnitStrc* pTarget, int nParam, D2AiCmdStrc* pAiCmd)
{
#line 1146 "D2Game\\src\\Ai\\AiBaal.cpp"
    const D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__));
    if (!pMonStatsTxtRecord)
    {
        return;
    }

    switch (nParam)
    {
    case 0:
        AITACTICS_Idle(pGame, pUnit, 5);
        return;
    case 5:
        if (pAiCmd)
        {
            sub_00000001404A8850(pGame, pUnit, pAiCmd->nCmdParam[1], pAiCmd->nCmdParam[2]);
        }
        else
        {
            AITACTICS_Idle(pGame, pUnit, 5);
        }
        return;
    case 4:
        sub_00000001404A8320(pGame, pUnit, 16);
        return;
    case 3:
        sub_00000001404A7F70(pGame, pUnit, pTarget, 6, 1);
        return;
    case 2:
    case 6:
        sub_00000001404A86A0(pGame, pUnit, pTarget, 12, 0);
        return;
    case 9:
        sub_00000001404A7BC0(pGame, pUnit, 9, 315, pTarget, 0, 0, 0);
        return;
    case 11:
#line 1190 "D2Game\\src\\Ai\\AiBaal.cpp"
        sub_000000014033EFB0(pUnit, 316, 1, 0, __FILE__, __LINE__);
        sub_00000001404A7BC0(pGame, pUnit, 10, 316, pTarget, 0, 0, 0);
        return;
    case 13:
        sub_00000001404A7BC0(pGame, pUnit, 4, 318, pTarget, 0, 0, 0);
        return;
    case 10:
        sub_00000001404A78E0(pGame, pUnit, 5, pTarget);
        return;
    case 12:
        sub_00000001404A7BC0(pGame, pUnit, 8, 317, pTarget, 0, 0, 0);
        return;
    case 8:
        if (!pTarget)
        {
            sub_00000001405AA860(pGame, pUnit, pAiControl, pTarget, 0, pAiCmd);
            return;
        }

        if (pMonStatsTxtRecord->nSkills[5] > 0 && (STATLIST_GetMaxLifeFromUnit(pTarget) > sub_00000001402F4E20(pTarget) || UNITS_GetUnitType(pTarget) != 0))
        {
            sub_00000001404A7BC0(pGame, pUnit, pMonStatsTxtRecord->nSkillMode[5], pMonStatsTxtRecord->nSkills[5], pTarget, 0, 0, 0);
        }
        else if (pMonStatsTxtRecord->nSkills[6] > 0 && UNITS_GetUnitType(pTarget) == 0)
        {
            sub_00000001404A7BC0(pGame, pUnit, pMonStatsTxtRecord->nSkillMode[6], pMonStatsTxtRecord->nSkills[6], pTarget, 0, 0, 0);
        }
        return;
    case 14:
    {
        if (!pTarget)
        {
            sub_00000001405AA860(pGame, pUnit, pAiControl, nullptr, 0, pAiCmd);
            return;
        }

        const int nX = UNITS_GetClientX(pUnit);
        const int nY = UNITS_GetClientY(pUnit);
        const int nTargetX = UNITS_GetClientX(pTarget);
        const int nTargetY = UNITS_GetClientY(pTarget);
        int nDistance = DRLG_UnitEdgeDistance(pUnit, pTarget);
        if (!nDistance)
        {
            nDistance = 1;
        }
        int nFinalX = nX + 25 * (nX - nTargetX) / nDistance;
        int nFinalY = nY + 25 * (nY - nTargetY) / nDistance;

#line 1243 "D2Game\\src\\Ai\\AiBaal.cpp"
        if (UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__) == 709)
        {
            sub_00000001404A7BC0(pGame, pUnit, pMonStatsTxtRecord->nSkillMode[4], pMonStatsTxtRecord->nSkills[4], nullptr, nTargetX, nTargetY, 0);
            return;
        }

#line 1247 "D2Game\\src\\Ai\\AiBaal.cpp"
        const int nClassId = (short)UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        if (sub_0000000140509CC0(pGame, pRoom, nullptr, nClassId, &nFinalX, &nFinalY, 0))
        {
            sub_00000001404A7BC0(pGame, pUnit, pMonStatsTxtRecord->nSkillMode[4], pMonStatsTxtRecord->nSkills[4], nullptr, nFinalX, nFinalY, 0);
        }
        else
        {
            sub_00000001405AA860(pGame, pUnit, pAiControl, pTarget, 0, pAiCmd);
        }
        return;
    }
    case 15:
        sub_00000001405AAE60(pGame, pUnit, pAiControl);
        AITACTICS_Idle(pGame, pUnit, 5);
        return;
    default:
        AITACTICS_Idle(pGame, pUnit, 5);
        return;

    case 1:
    {
        int nDelay = 35;
        const unsigned char nDifficulty = sub_000000014048FF40(pGame, pUnit).nDifficulty;
        switch (nDifficulty)
        {
        case 1:
            nDelay = 15;
            break;
        case 2:
            nDelay = 5;
            break;
        }
        AITACTICS_Idle(pGame, pUnit, nDelay);
        return;
    }
    }
}
