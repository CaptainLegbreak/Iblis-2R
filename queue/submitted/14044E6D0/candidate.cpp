#include "D2Assert.h"
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x08 - 0x04];
    struct D2GameStrc* pGame;               // 0x08
    char unk0x10;                           // 0x10
    unsigned char bNotIntro;                // 0x11
    char unk0x12;                           // 0x12
    unsigned char nState;                   // 0x13
    unsigned char fLastState;               // 0x14
    char unk0x15[0x1C - 0x15];
    unsigned char nStatusFlags;             // 0x1C
    char unk0x1D[0x20 - 0x1D];
    char aQuestDataEx[0x11];                // 0x20
    unsigned char exitHandled;              // 0x31
    char unk0x32[0x270 - 0x32];
    void* pCallback[4];                     // 0x270
    char unk0x290[0x310 - 0x290];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x170 - 0x107];
    int frame;                              // 0x170
    char unk0x174[0x21D8 - 0x174];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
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
    char unk0x1C[0x30 - 0x1C];
    D2AiControlStrc* pAiControl;            // 0x30
    struct D2PathInfoStrc* pPathInfo;         // 0x38
    char unk0x40[0x68 - 0x40];
    int nState;                             // 0x68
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
    unsigned char nDifficulty;              // 0x38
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
struct SlotState_14038CB80;
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, SlotState_14038CB80* pState);   // 0x000000014038CB80
void D2GAME_ModeChange(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x000000014038C4A0
__forceinline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTargetUnit)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, (SlotState_14038CB80*)&tModeChange);
    tModeChange.target = pTargetUnit;
    D2GAME_ModeChange(pGame, &tModeChange, 1);
}
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
int sub_00000001403D4A30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x00000001403D4A30
// iblis: differs the third argument is the unit to walk to, passed whole in r8
struct Game;
struct Unit;
int AITACTICS_UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
inline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    AITACTICS_UseSkill((Game*)pGame, (Unit*)pUnit, nMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
}
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
    int nVelocity;                          // 0x24
    unsigned char nMaxDistance;             // 0x28
};
D2UnitStrc* sub_00000001403BCF90(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pDistance, int* pCombat);   // 0x00000001403BCF90
void sub_00000001403BC5D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x00000001403BC5D0
struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStates;                            // 0x2D0
    char unk0x2D4[0xF60 - 0x2D4];
    int nMonStatsTxtRecordCount;            // 0xF60
    char unk0xF9C[0x1500 - 0xF9C];
    int* pLimit_1500;                       // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
int sub_0000000140447EB0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, D2UnitStrc* pTarget, int nX, int nY);   // 0x0000000140447EB0
inline int MONSTERS_ValidateMonsterId(unsigned char nVersion, int nMonsterId)
{
    const int nRecords = DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount;
    return nMonsterId >= nRecords ? -1 : nMonsterId;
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
__forceinline unsigned int AI_RollSeed(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nHighSeed;
    nSeed += 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
__forceinline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed);
}
__forceinline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed) % 100;
}
// Walks to the target along one of two kinds of path.
__forceinline int AITACTICS_WalkToTargetWithRandomPathType(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nNewDistance, int bDeleteEvent)
{
    int nPathType = 6;
    if ((AI_RollUnitSeed(pUnit) & 0xFF) < 128)
        nPathType = 5;
    AITACTICS_SetAiParam(pUnit, nPathType, 0, nNewDistance);
    return sub_00000001403D4A30(pGame, pUnit, pTarget, 2, 0, 0, 1, bDeleteEvent ? 4 : 0);
}
__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return AI_RollSeed(pSeed) % (unsigned int)nMax;
    return AI_RollSeed(pSeed) & (nMax - 1);
}
struct D2AiFindArgsStrc
{
    D2UnitStrc* pResult;                    // 0x00
    D2UnitStrc* pSecond;                    // 0x08
    char unk0x10[0x18 - 0x10];
    int nDistance;                          // 0x18
    int nSecondDistance;                    // 0x1C
    int nMaxDistance;                       // 0x20
    char unk0x24[0x28 - 0x24];
    bool bAnyUndead;                        // 0x28
    char unk0x29[0x30 - 0x29];
    bool bBosses;                           // 0x30
    char unk0x31[0x34 - 0x31];
    int nCount;                             // 0x34
    int nLife;                              // 0x38
    char unk0x3C[0x68 - 0x3C];
};
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_14032D5F0 pfnCallback);   // 0x000000014032D5F0
int sub_000000014044E420(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiFindArgsStrc* pArgs);   // 0x000000014044E420
int sub_00000001403B0540(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403B0540
// iblis: differs the iterator hands every callback a third argument, which this one leaves unused
int sub_00000001403B06D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403B06D0
// iblis: differs the iterator hands every callback a third argument, which this one leaves unused
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;             // 0x08
    char unk0x10[0x4];
    unsigned char nState;                   // 0x14
};
// Inlined here: it had its own body in build 95032.
__forceinline void QUESTS_SetState_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
struct Unit_140237D10;
struct Link_140237D10;
void sub_0000000140237D10(Unit_140237D10* pUnit, Link_140237D10* pTarget);   // 0x0000000140237D10
int sub_00000001403D44E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, unsigned long long pTarget);   // 0x00000001403D44E0
inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pGame->pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuest)
            return pQuestData;
    }
    return nullptr;
}
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}
struct D2Act2Quest1Strc
{
    char unk0x00[0x11];
    unsigned char bStatusIterated;          // 0x11
};
inline void ACT2Q1_OnRadamentActivated(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 8);
    if (!pQuestData || pQuestData->bNotIntro != 1 || (pQuestData->fLastState >= 3 && pQuestData->nState >= 2))
        return;
    if (DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit)) != 49)
        return;
    pQuestData->pCallback[2] = nullptr;
    bool bStepped = false;
    if (pQuestData->fLastState < 3)
    {
        bStepped = true;
        QUESTS_SetState_Inline(pQuestData, 3);
    }
    if (pQuestData->nState < 2)
    {
        pQuestData->nStatusFlags = 0;
        D2Act2Quest1Strc* pQuestDataEx = (D2Act2Quest1Strc*)pQuestData->aQuestDataEx;
        bool bIterate = false;
        if (!pQuestDataEx->bStatusIterated)
        {
            pQuestDataEx->bStatusIterated = 1;
            bIterate = true;
        }
        pQuestData->nState = 2;
        if (bIterate)
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001403B0540);
        bStepped = true;
    }
    if (bStepped)
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001403B06D0);
}

// AITHINK_Fn022_GreaterMummy: strikes in combat; otherwise heals or raises the undead around it, breathes at a far target, and closes in slowly. Radament also starts his quest.
// 0x000000014044E6D0
void sub_000000014044E6D0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    int nDistance = pAiTickParam->nTargetDistance;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    if (pAiTickParam->bCombat && (int)(AI_RollSeed(&pUnit->pSeed) % 100) < pMonStatsTxt->wAiParam[0][nDifficulty])
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    if (nDistance < 5 && AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[0][nDifficulty])
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        return;
    }
    D2_ASSERT(pUnit);
    D2AiFindArgsStrc tArgs;
    tArgs.pResult = nullptr;
    tArgs.pSecond = nullptr;
    // non-original, no code: an empty loop; it settles which registers the values around it get.
    for (int nOnce = 1; nOnce; --nOnce) {}
    tArgs.nMaxDistance = pMonStatsTxt->wAiParam[4][nDifficulty] * pMonStatsTxt->wAiParam[4][nDifficulty];
    tArgs.nCount = 0;
    tArgs.nLife = 0;
    tArgs.bAnyUndead = false;
    tArgs.bBosses = false;
    
    if (pUnit->dwClassId == MONSTERS_ValidateMonsterId(pGame->nVersion, 229))
    {
        ACT2Q1_OnRadamentActivated(pGame, pUnit);
        tArgs.bAnyUndead = true;
        tArgs.nMaxDistance = (pMonStatsTxt->wAiParam[4][nDifficulty] + 10) * (pMonStatsTxt->wAiParam[4][nDifficulty] + 10);
        if (!nDifficulty)
            tArgs.bBosses = true;
    }
    sub_00000001403BC5D0(pGame, pUnit, &tArgs, (void*)sub_000000014044E420, 1);
    
    D2UnitStrc* pActionTarget = tArgs.pSecond;
    if (pMonStatsTxt->nSkill[1] >= 0 && pActionTarget && AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[2][nDifficulty])
    {
        sub_0000000140237D10((Unit_140237D10*)pUnit, (Link_140237D10*)pActionTarget);
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pActionTarget, 0, 0);
        return;
    }
    pActionTarget = tArgs.pResult;
    if (pActionTarget && AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[1][nDifficulty] && sub_0000000140447EB0(pGame, pUnit, pMonStatsTxt->nSkill[0], pActionTarget, 0, 0))
    {
        sub_0000000140237D10((Unit_140237D10*)pUnit, (Link_140237D10*)pActionTarget);
        sub_00000001403D44E0(pGame, pUnit, pMonStatsTxt->nSkill[0], (unsigned long long)pActionTarget);
        return;
    }
    if (pMonStatsTxt->nSkill[2] >= 0 && AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[3][nDifficulty])
    {
        D2UnitStrc* pNearTarget = sub_00000001403BCF90(pGame, pUnit, &nDistance, nullptr);
        if (pNearTarget)
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[2], pMonStatsTxt->nSkill[2], pNearTarget, 0, 0);
            return;
        }
    }
    if (tArgs.nLife <= 0)
    {
        AITACTICS_SetAiParam(pUnit, 0, 50, 0);
        sub_00000001403D4A30(pGame, pUnit, pTarget, 2, 0, 0, 3, 0);
        return;
    }
    if (AI_RollPercentage(pUnit) < 50)
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 0);
    else
        sub_00000001403D47E0(pGame, pUnit, 6);
}
