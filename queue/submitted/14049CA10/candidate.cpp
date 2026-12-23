#include "D2Assert.h"
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x170 - 0x107];
    int frame;                              // 0x170
};
struct D2GameStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2MonStatsTxt;
struct D2AiControlStrc;
struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned short nTypeFlags;              // 0x1A
    char unk0x1C[0x38 - 0x1C];
    D2AiControlStrc* pAiControl;            // 0x38
    struct D2PathInfoStrc* pPathInfo;         // 0x40
    char unk0x48[0x70 - 0x48];
    int nState;                             // 0x70
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x10 - 0x08];
    unsigned short nTargetX;                // 0x10
    unsigned short nTargetY;                // 0x12
    char unk0x14[0x70 - 0x14];
    struct D2UnitStrc* pTargetUnit;         // 0x70
};
struct D2SkillListStrc
{
    struct D2SkillStrc* pFirstSkill;                      // 0x00
    void* pLeftSkill;                       // 0x08
    void* pRightSkill;                      // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                                 // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x38 - 0x30];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0x88 - 0x40];
    struct D2StatListStrc* stats;           // 0x88
    char unk0x90[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x124 - 0x108];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x148 - 0x12C];
    struct UnitEvent* pLinkedUnits;         // 0x148
    char unk0x150[0x1BD - 0x150];
    unsigned char nVersion;                 // 0x1BD
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x1C4 - 0xC0];
    short nSkill[8];                        // 0x1C4
    unsigned char nSkillMode[8];            // 0x1D4
};
struct D2AiControlStrc
{
    int nState;                             // 0x00
    char unk0x04[0x44 - 0x04];
    int dwAiParam[3];                       // 0x44
    struct AiCommand* pCommands;            // 0x50
    char unk0x58[0x60 - 0x58];
    struct D2GameStrc* pGame;               // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2MonStats2Txt
{
    char unk0x00[0x0E];
    unsigned char nMeleeRng;                // 0x0E
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x20 - 0x18];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    D2MonStats2Txt* pMonstats2Txt;          // 0x30
    char unk0x38[0x3C - 0x38];
    unsigned char nDifficulty;              // 0x3C
};
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* unit;                       // 0x08
    D2UnitStrc* target;                     // 0x10
    int x, y;                               // 0x18
    unsigned char direction, event;         // 0x20
    unsigned short pad22;
    int velocity;                           // 0x24
    unsigned char distance, pad29;          // 0x28
    unsigned short pad2A;
};
struct SlotState_1403E5120;
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, SlotState_1403E5120* pState);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x00000001403E4A40
__forceinline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTargetUnit)
{
    ModeChange tModeChange;
    sub_00000001403E5120(pUnit, nMode, (SlotState_1403E5120*)&tModeChange);
    tModeChange.target = pTargetUnit;
    sub_00000001403E4A40(pGame, &tModeChange, 1);
}
void sub_000000014042C5B0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x000000014042C5B0
int sub_000000014042C800(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x000000014042C800
// iblis: differs the third argument is the unit to walk to, passed whole in r8
inline void AITACTICS_WalkToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
struct Game;
struct Unit;
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430
inline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    UseSkill((Game*)pGame, (Unit*)pUnit, nMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
}
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
    int nVelocity;                          // 0x24
    unsigned char nMaxDistance;             // 0x28
};
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x10 - 0x08];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
inline int PATH_GetXPosition(D2PathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->nXPos;
}
inline int PATH_GetYPosition(D2PathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->nYPos;
}
__forceinline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nXPos;
    default:
        if (pUnit->pPath)
            return PATH_GetXPosition(pUnit->pPath);
        return 0;
    }
}
__forceinline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nYPos;
    default:
        if (pUnit->pPath)
            return PATH_GetYPosition(pUnit->pPath);
        return 0;
    }
}
int sub_000000014042CC10(void* pGame, void* pUnit, int nX, int nY, unsigned char nDistance, int nZero, short nFlags);   // 0x000000014042CC10
int AITACTICS_WalkCloseToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x000000014042CEE0
int sub_0000000140281450(D2UnitStrc* pUnit);   // 0x0000000140281450
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x1C
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStates;                            // 0x2D0
    char unk0x2D4[0xF98 - 0x2D4];
    int nMonStatsTxtRecordCount;            // 0xF98
    char unk0xF9C[0x1500 - 0xF9C];
    int* pLimit_1500;                       // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int AIUTIL_IsGettingHit(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return 0;
    const int nAiState = pUnit->pMonsterData->nState;
    return nAiState == 3 || nAiState == 19;
}
inline int MONSTERS_ValidateMonsterId(unsigned char nVersion, int nMonsterId)
{
    const int nRecords = DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount;
    return nMonsterId >= nRecords ? -1 : nMonsterId;
}
__forceinline unsigned int* StateBits(D2StatListStrc* pStats)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xB30);
}
__forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    default:
        return 0;
    case 0:
    case 1:
    case 3:
        if (nState < DATATBLS_GetDataTables(pUnit->nVersion)->nStates)
        {
            D2StatListStrc* pStats = pUnit->stats;
            if (!pStats)
                return 0;
            if (pStats->nFlags >= 0)
                return 0;
            return (StateBits(pStats)[unsigned(nState) >> 5] & (1u << (unsigned(nState) & 31))) != 0;
        }
        return 0;
    }
}
inline D2PathInfoStrc* MONSTERS_GetPathInfo(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc* const& pMonsterData = pUnit->pMonsterData;
    if (pMonsterData)
        return pMonsterData->pPathInfo;
    return nullptr;
}
// How the monster moves next: its path type, speed and distance; 0 leaves one as it is.
inline void MONSTERMODE_SetVelocityParams(D2PathInfoStrc* pPathInfo, int nPathType, int nVelocity, unsigned char nMaxDistance)
{
    if (nPathType)
        pPathInfo->nField20 = nPathType;
    if (nVelocity)
        pPathInfo->nVelocity = nVelocity;
    if (nMaxDistance)
    {
        if (nMaxDistance >= 78)
            nMaxDistance = 77;
        pPathInfo->nMaxDistance = nMaxDistance;
    }
}
inline void AITACTICS_SetAiParam(D2UnitStrc* pUnit, int nParam, int nValue, unsigned char nArg)
{
    MONSTERMODE_SetVelocityParams(MONSTERS_GetPathInfo(pUnit), nParam, nValue, nArg);
}
inline unsigned int AI_RollSeed(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed);
}
inline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed) % 100;
}
// Walks to the target along one of two kinds of path.
inline int AITACTICS_WalkToTargetWithRandomPathType(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nNewDistance, int bDeleteEvent)
{
    int nPathType = 6;
    if ((AI_RollUnitSeed(pUnit) & 0xFF) < 128)
        nPathType = 5;
    AITACTICS_SetAiParam(pUnit, nPathType, 0, nNewDistance);
    return sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, bDeleteEvent ? 4 : 0);
}
// Walks away from the target, at most so many steps.
__forceinline int AITACTICS_WalkAwayFromTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nMaxDistance, int bDeleteEvent)
{
    if (!pUnit || !pTarget)
        return 0;
    if (nMaxDistance > 5)
        AITACTICS_SetAiParam(pUnit, 0, 0, nMaxDistance);
    const short nFlags = bDeleteEvent ? 4 : 0;
    const int nY = CLIENTS_GetUnitY(pTarget);
    const int nX = CLIENTS_GetUnitX(pTarget);
    return sub_000000014042CC10(pGame, pUnit, nX, nY, nMaxDistance, 0, nFlags);
}
inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return AI_RollSeed(pSeed) % (unsigned int)nMax;
    return AI_RollSeed(pSeed) & (nMax - 1);
}
inline void AITACTICS_WalkToTargetWithPathType13(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    AITACTICS_SetAiParam(pUnit, 13, 0, 0);
    AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, nFlags);
}

// AITHINK_Fn026_Arach: fights until it is hurt, then lays a web or backs off until it has mended; otherwise closes in now and then.
// 0x000000014049CA10
void sub_000000014049CA10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int nDistance = pAiTickParam->nTargetDistance;
    const int bCombat = pAiTickParam->bCombat;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    unsigned char nDifficulty = pAiTickParam->nDifficulty;
    D2SeedStrc* pSeed = &pUnit->pSeed;
    const int nLife = sub_0000000140281450(pUnit);
    if (pAiControl->dwAiParam[0] == 1)
    {
        pAiControl->dwAiParam[1] = 0;
        if (nLife > 75)
        {
            pAiControl->dwAiParam[0] = 0;
            if ((int)(AI_RollSeed(pSeed) % 100) < pMonStatsTxt->wAiParam[2][nDifficulty])
            {
                pAiControl->dwAiParam[0] = 2;
                AITACTICS_WalkToTargetWithPathType13(pGame, pUnit, pTarget, 0);
                return;
            }
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 6, 0);
            return;
        }
        if (bCombat && pMonStatsTxt->wAiParam[0][nDifficulty] > 25 && (int)(AI_RollSeed(pSeed) % 100) < pMonStatsTxt->wAiParam[0][nDifficulty] - 25)
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        if (nDistance < pMonStatsTxt->wAiParam[3][nDifficulty] || AIUTIL_IsGettingHit(pUnit))
        {
            AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 4, 0);
            return;
        }
        pAiControl->dwAiParam[0] = 0;
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 12, 0);
        return;
    }
    if (bCombat)
    {
        pAiControl->dwAiParam[0] = 2;
        if ((int)(AI_RollSeed(pSeed) % 100) < pMonStatsTxt->wAiParam[0][nDifficulty])
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        if (nLife < pMonStatsTxt->wAiParam[4][nDifficulty])
        {
            pAiControl->dwAiParam[0] = 1;
            if (pMonStatsTxt->nSkill[0] < 0 || STATES_CheckState(pUnit, 22))
            {
                AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 8, 0);
                return;
            }
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], nullptr, 0, 0);
            return;
        }
        if ((int)(AI_RollSeed(pSeed) % 100) < pMonStatsTxt->wAiParam[1][nDifficulty])
        {
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
            return;
        }
        sub_000000014042C5B0(pGame, pUnit, 15);
        return;
    }
    if (!AIUTIL_IsGettingHit(pUnit) && pAiControl->dwAiParam[1] != 1)
    {
        ++pAiControl->dwAiParam[2];
        if (pAiControl->dwAiParam[2] > 20)
            pAiControl->dwAiParam[2] = 0;
        pAiControl->dwAiParam[1] = 0;
        if (pAiControl->dwAiParam[2] != 1 || (int)(AI_RollSeed(pSeed) % 100) >= pMonStatsTxt->wAiParam[2][nDifficulty])
        {
            if ((int)(AI_RollSeed(pSeed) % 100) < 20)
            {
                AITACTICS_WalkCloseToUnit(pGame, pUnit, 6);
                return;
            }
            sub_000000014042C5B0(pGame, pUnit, 15);
            return;
        }
        pAiControl->dwAiParam[1] = 1;
        AITACTICS_WalkToTargetWithPathType13(pGame, pUnit, pTarget, 0);
        return;
    }
    pAiControl->dwAiParam[1] = 1;
    AITACTICS_WalkToTargetWithPathType13(pGame, pUnit, pTarget, 0);
}
