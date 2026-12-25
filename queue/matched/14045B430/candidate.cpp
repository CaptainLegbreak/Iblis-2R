#include "D2Assert.h"
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x69];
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
    unsigned char nTypeFlags8;              // 0x1A
    char unk0x1B[0xF];
    short nBaseClassId;                     // 0x2A
    char unk0x2C[0x4];
    D2AiControlStrc* pAiControl;            // 0x38
    struct D2PathInfoStrc* pPathInfo;         // 0x40
    char unk0x48[0x30];
    int nState;                             // 0x70
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x8];
    unsigned short nTargetX;                // 0x10
    unsigned short nTargetY;                // 0x12
    char unk0x14[0x5C];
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
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x8];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0x48];
    struct D2StatListStrc* stats;           // 0x88
    char unk0x90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x1C];
    struct UnitEvent* pLinkedUnits;         // 0x148
    char unk0x150[0x6D];
    unsigned char nVersion;                 // 0x1BD
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x104];
    short nSkill[8];                        // 0x1C4
    unsigned char nSkillMode[8];            // 0x1D4
};
struct D2AiControlStrc
{
    int nState;                             // 0x00
    char unk0x04[0x40];
    int dwAiParam[3];                       // 0x44
    struct AiCommand* pCommands;            // 0x50
    char unk0x58[0x8];
    struct D2GameStrc* pGame;               // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x8];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x8];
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
int AITACTICS_MoveToTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x00000001403D4A30
// iblis: differs the third argument is the unit to walk to, passed whole in r8
inline void AITACTICS_WalkToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
    int nVelocity;                          // 0x24
    unsigned char nMaxDistance;             // 0x28
};
void sub_00000001403BC5D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x00000001403BC5D0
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
    D2_ASSERT(pUnit);
    unsigned long long nSeed = 0x6AC690C5ull * pUnit->pSeed.nLowSeed + pUnit->pSeed.nHighSeed;
    pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32);
    pUnit->pSeed.nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
inline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return AI_RollUnitSeed(pUnit) % 100;
}
// Walks to the target along one of two kinds of path.
__forceinline int AITACTICS_WalkToTargetWithRandomPathType(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nNewDistance, int bDeleteEvent)
{
    int nPathType = 6;
    if ((AI_RollUnitSeed(pUnit) & 0xFF) < 128)
        nPathType = 5;
    AITACTICS_SetAiParam(pUnit, nPathType, 0, nNewDistance);
    return AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 2, 0, 0, 1, bDeleteEvent ? 4 : 0);
}
inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return AI_RollSeed(pSeed) % (unsigned int)nMax;
    return AI_RollSeed(pSeed) & (nMax - 1);
}
struct Record_14006CAE0
{
    char unk0x00[0x86];
    unsigned char size;                     // 0x86
    char unk0x87[0x175];
};
struct D2DataTablesStrc
{
    char unk0x000[0xF58];
    Record_14006CAE0* pMonStatsTxt;         // 0xF90
    unsigned long long nMonStatsTxtRecordCount;   // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
inline D2DataTablesStrc* DATATBLS_GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int DATATBLS_GetMonsterChainInfo(unsigned char nVersion, int nMonsterId)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetTables(nVersion);
    if (nMonsterId >= 0 && (unsigned long long)nMonsterId < pDataTables->nMonStatsTxtRecordCount)
        return pDataTables->pMonStatsTxt[nMonsterId].size;
    return 0;
}
inline int SKILLDESC_ValidateMonsterId(unsigned char nVersion, int nMonsterId)
{
    const int nRecords = (int)DATATBLS_GetTables(nVersion)->nMonStatsTxtRecordCount;
    return nRecords <= nMonsterId ? -1 : nMonsterId;
}
int sub_0000000140250090(unsigned char nVersion, int nId, int nDepth);   // 0x0000000140250090
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x000000014020F240
struct D2VileMotherArgsStrc
{
    char unk0x00[0x20];
    int nMaxDistance;                       // 0x20
    char unk0x24[0x4];
    int nLastInClass;                       // 0x28
    char unk0x2C[0x8];
    int nCounter;                           // 0x34
    char unk0x38[0x30];
};
bool sub_0000000140239DF0(D2UnitStrc* pUnit);   // 0x0000000140239DF0
unsigned int sub_00000001402EF9B0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001402EF9B0
// iblis: differs the game and the unit under the type names this unit uses
struct MonStatsRecord_140273F80
{
    char unk0x00[0x3C];
    unsigned int nCalc;                     // 0x70
};
MonStatsRecord_140273F80* sub_0000000140274000(unsigned char nVersion, int nId);   // 0x0000000140274000
MonStatsRecord_140273F80* sub_0000000140273F80(unsigned char nVersion, short nClassId);   // 0x0000000140273F80
int sub_000000014028DAE0(unsigned char nVersion, D2UnitStrc* pUnit, D2UnitStrc* pOther, unsigned int nCalc);   // 0x000000014028DAE0
int sub_000000014045B1F0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, const D2MonStatsTxt* pRecord);   // 0x000000014045B1F0
inline MonStatsRecord_140273F80* MONSTERS_GetSummonRecord(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return nullptr;
    if (pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlags8 & 2))
        return sub_0000000140274000(pUnit->nVersion, pUnit->pMonsterData->nBaseClassId);
    return sub_0000000140273F80(pUnit->nVersion, (short)pUnit->dwClassId);
}
inline bool MONSTERS_CanSummonMore(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nMax)
{
    if (!sub_0000000140239DF0(pUnit))
        return false;
    const unsigned int nMinions = sub_00000001402EF9B0(pGame, pUnit);
    MonStatsRecord_140273F80* pRecord = MONSTERS_GetSummonRecord(pUnit);
    if (pRecord && pRecord->nCalc != -1)
    {
        const unsigned int nLimit = sub_000000014028DAE0(pGame->nVersion, pUnit, pUnit, pRecord->nCalc);
        nMax = nLimit < 20 ? nLimit : 20;
    }
    return nMinions < nMax;
}

// AITHINK_Fn068_VileMother: bears young at a chance while it may have more; claws in combat, and otherwise closes in or circles.
// 0x000000014045B430
void sub_000000014045B430(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int bCombat = pAiTickParam->bCombat;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    unsigned long long nDifficulty = pAiTickParam->nDifficulty;
    const int nLastInClass = sub_0000000140250090(pGame->nVersion, SKILLDESC_ValidateMonsterId(pGame->nVersion, 301), DATATBLS_GetMonsterChainInfo(pGame->nVersion, pUnit->dwClassId));
    if (pAiControl->dwAiParam[0] < pMonStatsTxt->wAiParam[0][nDifficulty] && AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[2][nDifficulty])
    {
        bool bSpawn;
        if (STATLIST_GetUnitAlignment(pUnit) == 0)
        {
            D2VileMotherArgsStrc tArgs;
            tArgs.nMaxDistance = 25;
            tArgs.nLastInClass = nLastInClass;
            tArgs.nCounter = 0;
            sub_00000001403BC5D0(pGame, pUnit, &tArgs, nullptr, 10);
            bSpawn = tArgs.nCounter < pMonStatsTxt->wAiParam[1][nDifficulty];
        }
        else
        {
            bSpawn = sub_0000000140239DF0(pUnit) && MONSTERS_CanSummonMore(pGame, pUnit, pMonStatsTxt->wAiParam[1][nDifficulty]);
        }
        if (bSpawn && sub_000000014045B1F0(pGame, pUnit, pTarget, pMonStatsTxt))
        {
            ++pAiControl->dwAiParam[0];
            return;
        }
    }
    if (bCombat)
    {
        if (AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[3][nDifficulty])
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else
            sub_00000001403D47E0(pGame, pUnit, pMonStatsTxt->wAiParam[6][nDifficulty]);
        return;
    }
    if (pAiControl->dwAiParam[0] >= pMonStatsTxt->wAiParam[0][nDifficulty] || AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[4][nDifficulty])
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    if (AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[5][nDifficulty])
    {
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
        return;
    }
    sub_00000001403D47E0(pGame, pUnit, 15);
}
