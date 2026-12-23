#include "D2Assert.h"
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x170 - 0x107];
    int frame;                              // 0x170
};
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
    char unk0x00[0x68];
    short nVelocity;                        // 0x68
    short nRun;                             // 0x6A
    char unk0x6C[0x90 - 0x6C];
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
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x20 - 0x18];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x3C - 0x30];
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
struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2ActiveRoomDataStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2ActiveRoomDataStrc* data;             // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
inline int AIUTIL_IsGettingHit(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return 0;
    const int nAiState = pUnit->pMonsterData->nState;
    return nAiState == 3 || nAiState == 19;
}
inline void AITACTICS_WalkToTargetUnitWithSteps(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps)
{
    sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, nSteps, 0);
}
inline void AITACTICS_RunToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    sub_000000014042C800(pGame, pUnit, pTarget, 15, 0, 0, 1, nFlags);
}
inline void AITACTICS_RunToTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    sub_000000014042C800(pGame, pUnit, pTarget, 15, 0, 0, 1, 0);
}
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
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
    unsigned long long nSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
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
__forceinline int MONSTERS_GetRunVelocity(D2MonStatsTxt* pMonStatsTxt)
{
    int nVelocity = 0;
    if (pMonStatsTxt->nVelocity > 0)
    {
        const int nExcess = 100 * pMonStatsTxt->nRun / pMonStatsTxt->nVelocity - 100;
        const int nPositive = nExcess > 0 ? nExcess : 0;
        nVelocity = nPositive < 120 ? nPositive : 120;
    }
    return nVelocity;
}
bool sub_0000000140297EA0(D2UnitStrc* pUnit);   // 0x0000000140297EA0
// iblis: differs the unit under the type name this unit uses
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x00000001402593D0
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the game, the player and the quest flags under the type names this unit uses
inline int QUESTRECORD_IsDone(D2BitBufferStrc* pQuestFlags, int nQuest)
{
    D2_ASSERT(pQuestFlags);
    return pQuestFlags->pBuffer[2 * nQuest] & 1;
}
unsigned short sub_00000001402AB0A0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB0A0
inline int COLLISION_CheckMask(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask)
{
    return sub_00000001402AB0A0(pRoom, nX, nY, nMask);
}
inline D2AiControlStrc* AIGENERAL_GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}
inline void AIGENERAL_GetOwnerData(D2UnitStrc* pUnit, int* pOwnerGUID, int* pOwnerType)
{
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControl(pUnit);
    if (!pAiControl->pGame)
    {
        *pOwnerGUID = -1;
        return;
    }
    *pOwnerGUID = pAiControl->dwOwnerGUIDEx;
    *pOwnerType = pAiControl->dwOwnerTypeEx;
}
inline int AITACTICS_RunAwayFromTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nMaxDistance, int bDeleteEvent)
{
    if (!pUnit || !pTarget)
        return 0;
    if (nMaxDistance > 5)
        AITACTICS_SetAiParam(pUnit, 0, 0, nMaxDistance);
    const short nFlags = bDeleteEvent ? 4 : 0;
    const int nY = CLIENTS_GetUnitY(pTarget);
    const int nX = CLIENTS_GetUnitX(pTarget);
    return sub_000000014042CC10(pGame, pUnit, nX, nY, nMaxDistance, 1, nFlags);
}

// AITHINK_Fn048_ZakarumZealot: flees a player who has cleansed its temple; strikes, circles, and runs off once when badly hurt.
// 0x00000001404A1110
void sub_00000001404A1110(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int bCombat = pAiTickParam->bCombat;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    unsigned char nDifficulty = pAiTickParam->nDifficulty;
    const int nVelocity = MONSTERS_GetRunVelocity(pMonStatsTxt);
    const int nLifePercentage = sub_0000000140281450(pUnit);
    if (!sub_0000000140297EA0(pUnit))
    {
        D2UnitStrc* pPlayer = pTarget;
        if (pTarget)
        {
            if (pTarget->dwUnitType == 1)
            {
                int nOwnerGUID;
                int nOwnerType;
                AIGENERAL_GetOwnerData(pTarget, &nOwnerGUID, &nOwnerType);
                if (nOwnerType == 0)
                    pPlayer = sub_00000001403772D0(pGame, 0, nOwnerGUID);
            }
            if (pPlayer && pPlayer->dwUnitType == 0 && DATATBLS_GetActFromLevel(pGame->nVersion, DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit))) == 2
                && QUESTRECORD_IsDone(sub_000000014030DF30(pGame, pPlayer), 21))
            {
                AITACTICS_SetAiParam(pUnit, 0, nVelocity, 0);
                if (!AITACTICS_RunAwayFromTarget(pGame, pUnit, pTarget, 8, 1))
                    AITACTICS_WalkCloseToUnit(pGame, pUnit, 6);
                return;
            }
        }
    }
    if (AIUTIL_IsGettingHit(pUnit))
    {
        if (!pAiControl->dwAiParam[1] && nLifePercentage < pMonStatsTxt->wAiParam[2][nDifficulty])
        {
            pAiControl->dwAiParam[0] = 0;
            AITACTICS_SetAiParam(pUnit, 0, nVelocity, 0);
            if (AITACTICS_RunAwayFromTarget(pGame, pUnit, pTarget, 8, 1))
                return;
            pAiControl->dwAiParam[1] = 5;
        }
        const int nY = CLIENTS_GetUnitY(pUnit);
        const int nX = CLIENTS_GetUnitX(pUnit);
        if (COLLISION_CheckMask(UNITS_GetRoom(pUnit), nX, nY, 0x40))
        {
            if (bCombat)
                AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
            else
                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
            return;
        }
    }
    if (pAiControl->dwAiParam[1])
        --pAiControl->dwAiParam[1];
    if (bCombat)
    {
        if (pAiControl->dwAiParam[0] && (int)(AI_RollSeed(&pUnit->pSeed) % 100) >= pMonStatsTxt->wAiParam[0][nDifficulty])
        {
            pAiControl->dwAiParam[0] = 0;
            if ((int)(AI_RollSeed(&pUnit->pSeed) % 100) < 80)
                sub_000000014042C5B0(pGame, pUnit, 10);
            else
                AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
            return;
        }
        pAiControl->dwAiParam[0] = 1;
        if ((int)(AI_RollSeed(&pUnit->pSeed) % 100) < pMonStatsTxt->wAiParam[1][nDifficulty])
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        else
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    pAiControl->dwAiParam[0] = 0;
    if ((int)(AI_RollSeed(&pUnit->pSeed) % 100) < pMonStatsTxt->wAiParam[3][nDifficulty])
    {
        AITACTICS_SetAiParam(pUnit, 0, nVelocity, 0);
        AITACTICS_RunToTargetUnit(pGame, pUnit, pTarget);
        return;
    }
    AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
}
