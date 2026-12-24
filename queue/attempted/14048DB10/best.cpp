#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2PlayerDataStrc
{
    char unk0x000[0x1D8];
    int nTargetId;                          // 0x1D8
    int nTargetType;                        // 0x1DC
};
struct D2SkillIdStrc
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillIdStrc* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x28];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    union
    {
        D2MonsterDataStrc* pMonsterData;    // 0x010
        D2PlayerDataStrc* pPlayerData;      // 0x010
    };
    unsigned char nAct;                     // 0x018
    char unk0x19[0xF];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;                // 0x2D0
    char unk0x2D4[0xE8C];
    int nMissilesTxtRecordCount;              // 0x1160
    char unk0x1164[0x39C];
    void* pLimit_1500;                      // 0x1500: the experience table, the level limit first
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

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0

inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return nullptr;
}

inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = MONSTERS_GetAiControl(pUnit);
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}

struct Game_140291B00;
struct Entry_140291B00;
int sub_0000000140292180(Game_140291B00* pUnit, Entry_140291B00* pSkill, int nFlags);   // 0x0000000140292180

inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
        nLevel += sub_0000000140292180(reinterpret_cast<Game_140291B00*>(pUnit), reinterpret_cast<Entry_140291B00*>(pSkill), 0);
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nItemsTxtVersion));
}

struct ModeChange
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    void* pReserved20;                      // 0x20
    void* pReserved28;                      // 0x28
};
void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, ModeChange* pModeChange);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pModeChange, int bSet);   // 0x00000001403E4A40

inline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTarget)
{
    ModeChange tModeChange;
    sub_00000001403E5120(pUnit, nMode, &tModeChange);
    tModeChange.target = pTarget;
    sub_00000001403E4A40(pGame, &tModeChange, 1);
}

struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610

inline int SKILLS_Calc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

struct D2MonStatsTxt
{
    char unk0x00[0x68];
    short wVelocity;                        // 0x68
    short wRun;                             // 0x6A
    char unk0x6C[0x24];
    short aParamA[3];                       // 0x90
    short aParamB[3];                       // 0x96
    short aParamC[3];                       // 0x9C
    short aParamD[3];                       // 0xA2
    short aParamE[3];                       // 0xA8
    char unk0xAE[0x116];
    short nSkill;                           // 0x1C4
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x8];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonStatsTxt;            // 0x28
    char unk0x30[0xC];
    unsigned char nDifficulty;              // 0x3C
};
struct Record_1401B7560
{
    char unk0x00[0x190];
    int aCalcs[4];                          // 0x190
};
struct Game;
struct Unit;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
void SUNITDMG_KillMonster(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int bPetKill);   // 0x0000000140399A60
int sub_00000001404130C0(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001404130C0
int sub_00000001404B0570(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nArg4, int nArg5, int nVelocity, unsigned char nArg7);   // 0x00000001404B0570
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402CADB0
int sub_0000000140413D50(Game* pGame, Unit* pUnit, Unit* pTarget);   // 0x0000000140413D50
int sub_0000000140283680(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x0000000140283680
int sub_000000014042C800(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x000000014042C800
int sub_000000014042D870(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, D2UnitStrc* pTarget, int nDistance);   // 0x000000014042D870
int sub_000000014048DA20(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, void* pUnused, int nMode);   // 0x000000014048DA20
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x000000014042C5B0

inline D2SkillStrc* SKILLS_GetSkill(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    if (!pUnit->pSkills)
        return nullptr;
    for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
    }
    return nullptr;
}

inline int D2_Min(int a, int b)
{
    return a < b ? a : b;
}

// The unit that a player last aimed at.
inline D2UnitStrc* PLAYER_GetTarget(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    int nTargetType = 0;
    int nTargetId = -1;
    if (pUnit->dwUnitType == 0 && pUnit->pPlayerData)
    {
        nTargetType = pUnit->pPlayerData->nTargetType;
        nTargetId = pUnit->pPlayerData->nTargetId;
    }
    return sub_00000001403772D0(pGame, nTargetType, nTargetId);
}

inline void PLAYER_ResetTarget(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 0 && pUnit->pPlayerData)
    {
        pUnit->pPlayerData->nTargetId = 0;
        pUnit->pPlayerData->nTargetType = 0;
    }
}

// A helper that keeps near its owner, strikes the unit that the owner last aimed at or its own target, and dies after its number of strikes.
// 0x000000014048DB10
void sub_000000014048DB10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    D2MonStatsTxt* pMonStatsTxt;
    if (!pOwner || !(pMonStatsTxt = pAiTickParam->pMonStatsTxt))
    {
        sub_000000014042C5B0(pGame, pUnit, 10);
        return;
    }
    if (pAiControl->dwAiParam[0] == -1)
    {
        pAiControl->dwAiParam[0] = 3;
        const int nSkillId = pMonStatsTxt->nSkill;
        if (pMonStatsTxt->nSkill >= 0)
        {
            Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
            D2SkillStrc* pSkill = SKILLS_GetSkill(pUnit, nSkillId, -1);
            if (pSkillsTxt && pSkill)
                pAiControl->dwAiParam[0] = SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[2], nSkillId, SKILLS_GetSkillLevel(pUnit, pSkill, 1));
        }
    }
    else if (pAiControl->dwAiParam[0] == 0)
    {
        SUNITDMG_KillMonster(pGame, pUnit, pUnit, 1);
        return;
    }
    const int nOwnerDistance = sub_00000001404130C0(pUnit, pOwner);
    if (nOwnerDistance > 50)
    {
        sub_00000001404B0570(pGame, pOwner, pUnit, 3, 0, 0, 0);
        return;
    }
    int nVelocity = 100;
    if (pMonStatsTxt->wVelocity > 0)
        nVelocity = 100 * pMonStatsTxt->wRun / pMonStatsTxt->wVelocity - 100;
    if (nOwnerDistance > 28)
    {
        sub_00000001404B0570(pGame, pOwner, pUnit, 0, 0, D2_Min(nVelocity, 100), 0);
        return;
    }
    int nTargetDistance = pAiTickParam->nTargetDistance;
    int bCombat = pAiTickParam->bCombat;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    if (D2UnitStrc* pOwnerTarget = PLAYER_GetTarget(pGame, pOwner))
    {
        const int nDistance = UNITS_GetDistanceToOtherUnit(pUnit, pOwnerTarget);
        if (nDistance < pMonStatsTxt->aParamE[nDifficulty] && pUnit->nAct == pOwnerTarget->nAct && sub_0000000140413D50(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Unit*>(pOwnerTarget)))
        {
            pTarget = pOwnerTarget;
            nTargetDistance = nDistance;
            bCombat = sub_0000000140283680(pUnit, pOwnerTarget, 0, nullptr);
        }
        else
        {
            PLAYER_ResetTarget(pOwner);
        }
    }
    const int nKeepDistance = (pMonStatsTxt->aParamA[nDifficulty] + pMonStatsTxt->aParamB[nDifficulty]) / 2;
    if (pTarget && pAiControl->dwAiParam[1] < pGame->dwGameFrame)
    {
        if (static_cast<int>(SEED_RollRandomNumber(&pUnit->pSeed) % 100) < pMonStatsTxt->aParamD[nDifficulty] && nTargetDistance < pMonStatsTxt->aParamE[nDifficulty])
        {
            if (bCombat)
            {
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
                --pAiControl->dwAiParam[0];
                pAiControl->dwAiParam[1] = pGame->dwGameFrame + 10 * pMonStatsTxt->aParamC[nDifficulty];
            }
            else
            {
                sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, 0);
            }
            return;
        }
    }
    int bFailed;
    if (nOwnerDistance > pMonStatsTxt->aParamA[nDifficulty])
    {
        // the callee never reads its third argument, and the image stores none: what was passed isn't known
        bFailed = sub_000000014042D870(pGame, pUnit, nullptr, pOwner, nKeepDistance) == 0;
    }
    else if (nOwnerDistance < pMonStatsTxt->aParamB[nDifficulty])
    {
        bFailed = sub_000000014042D870(pGame, pUnit, nullptr, pOwner, nKeepDistance) == 0;
    }
    else
    {
        if (sub_000000014048DA20(pGame, pUnit, pOwner, nullptr, pAiControl->dwAiParam[2] ? 5 : 6))
            return;
        pAiControl->dwAiParam[2] = pAiControl->dwAiParam[2] == 0;
        if (sub_000000014048DA20(pGame, pUnit, pOwner, nullptr, pAiControl->dwAiParam[2] ? 5 : 6))
            return;
        bFailed = sub_000000014042D870(pGame, pUnit, nullptr, pOwner, nKeepDistance) == 0;
    }
    if (bFailed)
        sub_00000001404B0570(pGame, pOwner, pUnit, 1, 0, 0, 0);
}
