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
    char unk0x1C[0x2A - 0x1C];
    short nBaseClassId;                     // 0x2A
    char unk0x2C[0x38 - 0x2C];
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
    char unk0x90[0xF0 - 0x90];
    int nLastAttackerType;                                // 0xF0
    int nLastAttackerId;                                // 0xF4
    char unk0xF8[0x100 - 0xF8];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x124 - 0x108];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNodeType;                          // 0x130
    char unk0x134[0x148 - 0x134];
    struct UnitEvent* pLinkedUnits;         // 0x148
    char unk0x150[0x158 - 0x150];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x1BD - 0x160];
    unsigned char nVersion;                 // 0x1BD
};
struct AiCommand
{
    AiCommand* pNext;                       // 0x00
    AiCommand* pPrevious;                   // 0x08
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
    void* unk0x28;                          // 0x28
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x38 - 0x01];
    UnitEvent* pNext;                       // 0x38
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0x68 - 0x20];
    D2StatListStrc* pPrevLink;              // 0x68
    char unk0x70[0xD0 - 0x70];
    D2StatListStrc* first;                  // 0xD0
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
union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};
__forceinline unsigned int AI_RollSeed(D2SeedStrc* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = tSeed.nHighSeed;
    pSeed->nLowSeed = tSeed.nLowSeed;
    return pSeed->nLowSeed;
}
__forceinline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed);
}
inline int AITACTICS_WalkToTargetWithRandomPathType(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nNewDistance, int bDeleteEvent)
{
    int nPathType = 6;
    if ((AI_RollUnitSeed(pUnit) & 0xFF) < 128)
        nPathType = 5;
    AITACTICS_SetAiParam(pUnit, nPathType, 0, nNewDistance);
    return sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, bDeleteEvent ? 4 : 0);
}
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x10 - 0x08];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
inline int PATH_GetXPosition(D2PathStrc* pPath)
{
    return pPath->nXPos;
}
inline int PATH_GetYPosition(D2PathStrc* pPath)
{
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
int AITACTICS_WalkCloseToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x000000014042CEE0
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
__forceinline void D2GAME_EVENTS_Delete(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    if (!pUnit)
        return;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent;)
    {
        UnitEvent* pNext = pEvent->pNext;
        if (pEvent->type == nType)
            sub_0000000140335020(pGame, pEvent);
        pEvent = pNext;
    }
}
struct AiCommandArgs
{
    int nCommand;                           // 0x00
    int nTargetType;                        // 0x04
    int y;                                  // 0x08
    int nKind;                              // 0x0C
    void* unk0x10;                          // 0x10
};
AiCommand* sub_0000000140339860(void* pGame, D2UnitStrc* pUnit);   // 0x0000000140339860
// iblis: differs its definition names the same command record Node_140339860 and the unit Unit_140339860
inline AiCommand* AIGENERAL_GetAiCommandFromParam(D2UnitStrc* pUnit, int nCommand)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    if (!pUnit->pMonsterData)
        return nullptr;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl)
        return nullptr;
    if (!pAiControl->pCommands)
        return nullptr;
    AiCommand* pCommand = pAiControl->pCommands->pNext;
    while (pCommand->nCommand != nCommand && pCommand != pAiControl->pCommands)
        pCommand = pCommand->pNext;
    return pCommand->nCommand == nCommand ? pCommand : nullptr;
}
inline void AIGENERAL_SetCurrentAiCommand(D2UnitStrc* pUnit, AiCommand* pCommand)
{
    if (pUnit->dwUnitType != 1)
        return;
    if (!pUnit->pMonsterData)
        return;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (pAiControl)
        pAiControl->pCommands = pCommand;
}
inline void AIGENERAL_CopyAiCommand(D2GameStrc* pGame, D2UnitStrc* pUnit, const AiCommand* pArgs)
{
    AiCommand* pCommand = sub_0000000140339860(nullptr, pUnit);
    *reinterpret_cast<AiCommandArgs*>(&pCommand->nCommand) = *reinterpret_cast<const AiCommandArgs*>(&pArgs->nCommand);
    AIGENERAL_SetCurrentAiCommand(pUnit, pCommand);
}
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
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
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
            if (pStats->dwFlags >= 0)
                return 0;
            return (StateBits(pStats)[unsigned(nState) >> 5] & (1u << (unsigned(nState) & 31))) != 0;
        }
        return 0;
    }
}
struct SkillRecord
{
    char unk0x00[0xA0];
    short nState;                           // 0xA0
};
struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nState);   // 0x000000014029D380
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
typedef int (*AiTargetFilter)(D2UnitStrc* pUnit, D2UnitStrc* pTarget);
int sub_0000000140485ED0(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140485ED0
D2UnitStrc* sub_0000000140485FC0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, int* pBestScore, int* pTargetCount, void* pArg6, AiTargetFilter pfFilter);   // 0x0000000140485FC0
int sub_0000000140486CD0(D2AiControlStrc* pAiControl, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nDistance, int nTargets, AiCommand* pCommand);   // 0x0000000140486CD0
void sub_000000014042CA70(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY);   // 0x000000014042CA70
int sub_000000014042CB20(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int y);   // 0x000000014042CB20
unsigned int sub_0000000140413400(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413400
int sub_000000014030FD90(D2UnitStrc* pUnit);   // 0x000000014030FD90
struct UnitLists_140377260
{
    char p0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

// 0x0000000140377260
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    UnitLists_140377260* pLists = reinterpret_cast<UnitLists_140377260*>(pGame);
    switch (nUnitType)
    {
    case 0:
        return &pLists->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pLists->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pLists->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pLists->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pLists->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnit = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppUnit)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppUnit; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    }
    return nullptr;
}
// AITHINK_Fn051_Diablo: keeps his fire shield up, picks one of sixteen actions by weight and carries it out, repeating the inferno while it lasts.
struct MonsterCounts
{
    bool seen704;                           // 0x00
    bool seen705;                           // 0x01
    bool seen709;                           // 0x02
    int count712;                         // 0x04
    int others;                         // 0x08
    int count711;                         // 0x0C
    int count731To733;                         // 0x10
    int radius;                             // 0x14
    char unk0x18[0x70 - 0x18];
};
struct Unit;
Unit* sub_00000001404155A0(Game*, Unit* origin, Unit* unit, MonsterCounts* counts);   // 0x00000001404155A0
void sub_0000000140414A50(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x0000000140414A50
D2UnitStrc* sub_00000001404A2E60(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001404A2E60
void* sub_0000000140430680(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMonster, int nMode, int nRings, short nFlags);   // 0x0000000140430680
__forceinline unsigned int AI_RollSeed2(D2SeedStrc* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = tSeed.nHighSeed;
    pSeed->nLowSeed = tSeed.nLowSeed;
    return pSeed->nLowSeed;
}
__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return AI_RollSeed2(pSeed) % (unsigned int)nMax;
    return AI_RollSeed2(pSeed) & (nMax - 1);
}
__forceinline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100);
}
inline void AIUTIL_CountMonsters(D2GameStrc* pGame, D2UnitStrc* pUnit, MonsterCounts* pCounts)
{
    pCounts->seen704 = false;
    pCounts->seen705 = false;
    pCounts->seen709 = false;
    pCounts->count712 = 0;
    pCounts->others = 0;
    pCounts->count711 = 0;
    pCounts->count731To733 = 0;
    pCounts->radius = 0x7FFFFFFF;
    sub_0000000140414A50(pGame, pUnit, pCounts, sub_00000001404155A0, 1);
}
inline bool AIUTIL_IsAlone(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, MonsterCounts* pCounts)
{
    AIUTIL_CountMonsters(pGame, pTarget ? pTarget : pUnit, pCounts);
    if (pCounts->seen704 || pCounts->seen709)
        return false;
    if (pTarget)
    {
        MonsterCounts tCounts;
        AIUTIL_CountMonsters(pGame, pUnit, &tCounts);
        if (tCounts.seen704 || tCounts.seen709)
            return false;
    }
    return true;
}
// 0x00000001404876F0
void sub_00000001404876F0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    AiCommand* pCommand = AIGENERAL_GetAiCommandFromParam(pUnit, 7);
    if (!pCommand)
    {
        AiCommand tArgs;
        tArgs.nCommand = 7;
        tArgs.nTargetType = CLIENTS_GetUnitX(pUnit);
        tArgs.y = CLIENTS_GetUnitY(pUnit);
        AIGENERAL_CopyAiCommand(pGame, pUnit, &tArgs);
        pCommand = AIGENERAL_GetAiCommandFromParam(pUnit, 7);
    }
    int nMax;
    int nCount;
    D2UnitStrc* pTarget = sub_0000000140485FC0(pGame, pUnit, (D2AiControlStrc*)pAiTickParam, &nMax, &nCount, pCommand, sub_0000000140485ED0);
    MonsterCounts tCounts;
    if (AIUTIL_IsAlone(pGame, pUnit, pTarget, &tCounts) && AI_RollPercentage(pUnit) < 33 && tCounts.count711 < 2 && tCounts.count712 < 10
        || !tCounts.count711 && tCounts.count712 < 4 && AI_RollPercentage(pUnit) < 15)
    {
        D2UnitStrc* pPlayer = sub_00000001404A2E60(pGame, pUnit);
        if (pPlayer)
            sub_0000000140430680(pGame, pPlayer, 711, 1, 4, 0x40);
    }
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    const int nAction = sub_0000000140486CD0(pAiControl, pUnit, pTarget, nMax, nCount, pCommand);
    if (nAction != 5 && pMonStatsTxt->nSkill[7] >= 0)
    {
        SkillRecord* pSkillsTxt = (SkillRecord*)sub_000000014006CD90(pGame->nVersion, pMonStatsTxt->nSkill[7]);
        if (pSkillsTxt && pSkillsTxt->nState >= 0 && !sub_000000014029D380(pUnit, pSkillsTxt->nState))
        {
            if (UseSkill((Game*)pGame, (Unit*)pUnit, pMonStatsTxt->nSkillMode[7], pMonStatsTxt->nSkill[7], (Unit*)pTarget, 0, 0, 0))
            {
                pAiControl->dwAiParam[0] = 0;
                return;
            }
        }
    }
    int bKeepAction = 0;
    switch (nAction)
    {
    case 1:
        AITACTICS_SetAiParam(pUnit, 0, 20, 0);
        sub_000000014042CA70(pGame, pUnit, CLIENTS_GetUnitX(pTarget), CLIENTS_GetUnitY(pTarget));
        break;
    case 2:
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        break;
    case 3:
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        break;
    case 4:
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 11, pTarget);
        break;
    case 5:
        if (pMonStatsTxt->nSkill[0] < 0)
        {
            sub_000000014042C5B0(pGame, pUnit, 2);
            break;
        }
        if (STATES_CheckState(pUnit, 12))
        {
            sub_000000014029D1C0(pUnit, 12, 0);
            sub_000000014042C5B0(pGame, pUnit, 2);
            break;
        }
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
        bKeepAction = 1;
        break;
    case 6:
        if (pMonStatsTxt->nSkill[2] >= 0)
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[2], pMonStatsTxt->nSkill[2], pTarget, 0, 0);
        else
            sub_000000014042C5B0(pGame, pUnit, 2);
        break;
    case 7:
        if (pMonStatsTxt->nSkill[1] >= 0)
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pTarget, 0, 0);
        else
            sub_000000014042C5B0(pGame, pUnit, 2);
        break;
    case 8:
        if (pMonStatsTxt->nSkill[3] >= 0)
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[3], pMonStatsTxt->nSkill[3], pTarget, 0, 0);
        else
            sub_000000014042C5B0(pGame, pUnit, 2);
        break;
    case 13:
        if (pMonStatsTxt->nSkill[5] >= 0)
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[5], pMonStatsTxt->nSkill[5], pTarget, 0, 0);
        else
            sub_000000014042C5B0(pGame, pUnit, 2);
        break;
    case 9:
        if (pMonStatsTxt->nSkill[6] >= 0)
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[6], pMonStatsTxt->nSkill[6], pTarget, 0, 0);
        else
            sub_000000014042C5B0(pGame, pUnit, 2);
        break;
    case 10:
        if (pMonStatsTxt->nSkill[4] >= 0)
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[4], pMonStatsTxt->nSkill[4], pTarget, 0, 0);
        else
            sub_000000014042C5B0(pGame, pUnit, 2);
        break;
    case 12:
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
        break;
    case 14:
        AITACTICS_SetAiParam(pUnit, 0, 50, 100);
        if (!sub_000000014042CB20(pGame, pUnit, pCommand->nTargetType, pCommand->y))
        {
            D2GAME_EVENTS_Delete(pGame, pUnit, 2);
            const int nX = CLIENTS_GetUnitX(pUnit);
            const int nY = CLIENTS_GetUnitY(pUnit);
            int nTargetX = pCommand->nTargetType;
            int nTargetY = pCommand->y;
            int nDistance = sub_0000000140413400(pUnit, nTargetX, nTargetY);
            int nDirectionX = 0;
            int nDirectionY = 0;
            if (nX < nTargetX)
                nDirectionX = -1;
            if (nX > nTargetX)
                nDirectionX = 1;
            if (nY < nTargetY)
                nDirectionY = -1;
            if (nY > nTargetY)
                nDirectionY = 1;
            nTargetX += (nDistance >> 1) * nDirectionX;
            nTargetY += (nDistance >> 1) * nDirectionY;
            AITACTICS_SetAiParam(pUnit, 0, 50, 100);
            if (!sub_000000014042CB20(pGame, pUnit, nTargetX, nTargetY))
            {
                D2GAME_EVENTS_Delete(pGame, pUnit, 2);
                sub_000000014042C5B0(pGame, pUnit, 2);
            }
        }
        break;
    case 15:
    {
        if (!pTarget || pTarget->dwUnitType != 0)
        {
            sub_000000014042C5B0(pGame, pUnit, 3);
            break;
        }
        const int nObjectId = sub_000000014030FD90(pTarget);
        if (!SUNIT_GetServerUnit(pGame, 2, nObjectId))
        {
            sub_000000014042C5B0(pGame, pUnit, 2);
            break;
        }
        if (pMonStatsTxt->nSkill[6] >= 0)
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[6], pMonStatsTxt->nSkill[6], nullptr, nObjectId, 2);
            break;
        }
        sub_000000014042C5B0(pGame, pUnit, 2);
        break;
    }
    case 16:
        AITACTICS_SetAiParam(pUnit, 0, 20, 0);
        AITACTICS_WalkCloseToUnit(pGame, pUnit, 5);
        break;
    default:
    {
        int nDelay = 12;
        switch (pAiTickParam->nDifficulty)
        {
        case 1:
            nDelay = 8;
            break;
        case 2:
            nDelay = 4;
            break;
        }
        sub_000000014042C5B0(pGame, pUnit, nDelay);
        break;
    }
    }
    if (!bKeepAction)
        pAiControl->dwAiParam[0] = 0;
    else
        pAiControl->dwAiParam[0] = nAction;
}
