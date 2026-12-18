// 0x000000014056F370  Source/D2Game/Skills/SkillAss.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo044_BladeSentinel (1.14d, Source/D2Game/SKILLS/SkillAss.cpp) and D2MOO (MIT):
// summons the blade sentinel on its owner and commands it to fly between the owner's place and the target.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;
struct D2SkillsTxt;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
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
    D2AiCmdStrc* pNext;                              // +0x00
    D2AiCmdStrc* pPrev;                              // +0x08
    int nCmdParam1;                                  // +0x10
    int nCmdParam2;                                  // +0x14
    int nCmdParam3;                                  // +0x18
    int nCmdParam4;                                  // +0x1C
    int nCmdParam5;                                  // +0x20
    int nCmdParam6;                                  // +0x24
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int D2GAME_GetSummonIdFromSkill(D2UnitStrc* pUnit, int bFromMonster, int nSkillId, int nSkillLevel, int* pSpawnMode, int* pX, int* pY);   // 0x0000000140433800
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* sub_000000014056E6A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel, int nCastId);   // 0x000000014056E6A0
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int SUNIT_TeleportUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int a6, int a7);   // 0x0000000140491CA0
void sub_00000001404A4A80(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiCmdStrc* pAiCmd);   // 0x00000001404A4A80
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
void sub_000000014034E5A0(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E5A0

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

// 0x000000014056F370
int SKILLS_SrvDo044_BladeSentinel(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    int nSpawnMode;
    if (D2GAME_GetSummonIdFromSkill(pUnit, 0, nSkillId, nSkillLevel, &nSpawnMode, nullptr, nullptr) < 0)
    {
#line 1766 "D2Game\\src\\Skills\\SkillAss.cpp"
        D2_ASSERT(false);
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);
    int nTargetX;
    int nTargetY;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nTargetX, &nTargetY))
    {
        return 0;
    }

    D2UnitStrc* pMonster = sub_000000014056E6A0(pGame, pUnit, 0, 0, pSkillsTxtRecord, nSkillId, nSkillLevel, GetUnitCastId(pUnit));
    if (!pMonster)
    {
        return 0;
    }

    STATLIST_SetUnitStat(pMonster, 12, STATLIST_UnitGetStatValue(pUnit, 12, 0), 0);
    const int nY = UNITS_GetClientY(pUnit);
    const int nX = UNITS_GetClientX(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    SUNIT_TeleportUnit(pGame, pMonster, pRoom, nX, nY, 0, 0);
    D2AiCmdStrc aiCmd = {};
    aiCmd.nCmdParam1 = 11;
    aiCmd.nCmdParam2 = UNITS_GetClientX(pUnit);
    aiCmd.nCmdParam3 = UNITS_GetClientY(pUnit);
    aiCmd.nCmdParam4 = nTargetX;
    aiCmd.nCmdParam5 = nTargetY;
    sub_00000001404A4A80(pGame, pMonster, &aiCmd);
    EVENT_DeleteEvent(pGame, pMonster, 2, 0);
    EVENT_SetEvent(pGame, pMonster, 2, pGame->dwGameFrame + 1, 0, 0, 0);
    sub_000000014034E5A0(pMonster, 0);
    return 1;
}
