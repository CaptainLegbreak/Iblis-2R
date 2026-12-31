#include "D2Assert.h"
struct D2GameStrc
{
    char unk0x00[0x101];
    unsigned char b101;                     // 0x101
    char unk0x102[0x2];
    unsigned char nSlot;                    // 0x104
    char unk0x105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    int dwGameType;                         // 0x108
    char unk0x10C[0x64];
    int frame;                              // 0x170
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2MonStatsTxt;
struct D2AiControlStrc;
struct GameInfoBase_1403DE390
{
    unsigned char nDifficulty;              // 0x00
    unsigned char nVersion;                 // 0x01
    int n04;                                // 0x04
};
struct GameInfo_1403DE390 : GameInfoBase_1403DE390
{
    unsigned char b08;                      // 0x08
};
struct MonsterInfo_1403DE390
{
    GameInfo_1403DE390 tGame;               // 0x00
    int n0C, n10, n14, n18, n1C, n20, n24, n28, n2C, n30, n34;
};
struct D2MonsterDataStrc
{
    char unk0x00[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    struct D2PathInfoStrc* pPathInfo;         // 0x40
    char unk0x40[0x30];
    union { int nState; unsigned short wMonsterFlags; };  // 0x70
    char unk0x74[0x4];
    MonsterInfo_1403DE390 tInfo;            // 0x78
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x68];
    struct D2UnitStrc* pTargetUnit;         // 0x70
    char unk0x78[0x47];
    unsigned char nStepNum;                 // 0xBF
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
    int nVelocity;                          // 0x24
    unsigned char nMaxDistance;             // 0x28
};
struct D2MonStats2Txt
{
    char unk0x00[0xE];
    unsigned char nMeleeRng;                // 0x0E
};
struct D2SkillListStrc
{
    struct D2SkillStrc* pFirstSkill;        // 0x00
    void* pLeftSkill;                       // 0x08
    void* pRightSkill;                      // 0x10
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[7];
    struct D2UnitStrc* pUnit;               // 0x08
    char unk0x10[8];
    int nSkillId;                           // 0x18
    char unk0x1C[0x1C];
    UnitEvent* pNext;                       // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                               // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x8];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0x48];
    struct StatList* stats;           // 0x88
    char unk0x90[0x58];
    int nOwnerType;                        // 0xE8
    int nOwnerId;                           // 0xEC
    char unk0xF0[0x10];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;                 // 0x128
    int nCastId;                            // 0x12C
    char unk0x130[0x18];
    struct UnitEvent* pEvents;              // 0x148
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
    D2GameStrc* pGame;                      // 0x60
    int nMinionOwnerType;                   // 0x68
    int nMinionOwnerId;                     // 0x6C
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
    D2MonStats2Txt* pLinkedMonStats;        // 0x30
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
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
struct Game;
struct Unit;
int AITACTICS_UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
inline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    AITACTICS_UseSkill((Game*)pGame, (Unit*)pUnit, nMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
}
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x8];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
__forceinline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = (unsigned long long)pSeed->nLowSeed * 0x6AC690C5 + (unsigned long long)pSeed->nHighSeed;
    pSeed->nHighSeed = *(unsigned int*)((char*)&nSeed + 4);
    pSeed->nLowSeed = *(unsigned int*)((char*)&nSeed + 0);
    return pSeed->nLowSeed;
}
__forceinline int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (((unsigned int)nMax - 1) & nMax)
        return SEED_Roll(pSeed) % nMax;
    return SEED_Roll(pSeed) & (nMax - 1);
}
__forceinline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTargetUnit)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, (SlotState_14038CB80*)&tModeChange);
    tModeChange.target = pTargetUnit;
    D2GAME_ModeChange(pGame, &tModeChange, 1);
}
int AITACTICS_MoveToTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x00000001403D4A30
// iblis: differs the same objects under the type names this unit uses
int sub_00000001403D4E40(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, unsigned char nDistance, int nZero, short nFlags);   // 0x00000001403D4E40
// iblis: differs the same objects under the type names this unit uses
D2UnitStrc* sub_00000001403BCF90(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pDistance, int* pCombat);   // 0x00000001403BCF90
// iblis: differs the same objects under the type names this unit uses
struct D2SkillsTxt_140466510
{
    short nSkillId;                         // 0x000
    char unk0x02[0x22];
    unsigned char nFlags24;                 // 0x024
    char unk0x25[0x7B];
    short nStateId;                         // 0x0A0
    short nTargetState;                     // 0x0A2
    char unk0xA4[0x234];
    unsigned char nAiType;                  // 0x2D8
};
struct D2SkillStrc
{
    D2SkillsTxt_140466510* pSkillsTxt;      // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char pad10[0x30];
    int nSkillLevel;                        // 0x40
    char pad44[0x8];
    int nOwnerGUID;                         // 0x4C
};
struct D2HirelingTxt_140466510
{
    char unk0x00[0x1C];
    int nLevel;                             // 0x1C
    char unk0x20[0x58];
    int nDefaultChance;                     // 0x78
    char unk0x7C[0x14];
    int nSkill[6];                          // 0x90
    int nChance[6];                         // 0xA8
    int nChancePerLvl[6];                   // 0xC0
    unsigned char nMode[6];                 // 0xD8
};
struct D2DataTablesStrc
{
    char pad0000[0x298];
    int nStatesTxtRecordCount;              // 0x298
    char pad029C[0xF1C];
    int nSkillsTxtRecordCount11B8;              // 0x11B8
    char pad11BC[0x324];
    int* pLimit_1500;                       // 0x14E0
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnk; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct StatRecord;
struct Record_1400DD5D0;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int GetTotal(StatList* pStats, int nLayerStat, StatRecord* pRecord);   // 0x000000014020BB70
int SKILLS_GetBonusSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130
// iblis: differs the same object under the type this unit uses
D2MonStatsTxt* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
// iblis: differs the same object under the type this unit uses
D2SkillsTxt_140466510* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
// iblis: differs the same object under the type this unit uses
D2HirelingTxt_140466510* sub_000000014026DD20(unsigned char nType, int bAlt, int nId, int nLevel);   // 0x000000014026DD20
// iblis: differs the same object under the type this unit uses
D2UnitStrc* sub_00000001404663C0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillsTxt_140466510* pSkillsTxt);   // 0x00000001404663C0
// iblis: differs the same object under the type this unit uses
unsigned int sub_0000000140255660(D2UnitStrc* pUnit, int nState);   // 0x0000000140255660
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402818C0
int UNITS_IsInMeleeRange(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x000000014023C6E0
void D2GAME_AssignSkill(D2UnitStrc* pUnit, int bLeftSkill, int nSkillId, unsigned int nOwnerId);   // 0x0000000140368060

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline unsigned char UNITS_GetVersion2(D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->nVersion; }
#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))
struct ExperienceRow
{
    int aMaxLevels[9];                      // 0x00
};
struct ExperienceTable
{
    ExperienceRow* pRows;                   // 0x00
    unsigned long long nRows;               // 0x08
    __forceinline ExperienceRow& operator[](unsigned long long n) { return pRows[n]; }
};
__forceinline int DATATBLS_GetMaxLevel(unsigned char nVersion, int nClass)
{
    if (nClass < 0 || nClass >= 8)
        nClass = 0;
    ExperienceTable* pTable = reinterpret_cast<ExperienceTable*>(&DATATBLS_GetDataTables(nVersion)->pLimit_1500);
    return (*pTable)[0].aMaxLevels[nClass];
}
inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
        nLevel += SKILLS_GetBonusSkillLevel(pUnit, pSkill, 0);
    return D2_MIN(D2_MAX(nLevel, 0), DATATBLS_GetMaxLevel(UNITS_GetVersion2(pUnit), 0));
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline D2MonsterDataStrc* MONSTERS_GetData(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return nullptr;
    return pUnit->pMonsterData;
}
inline int MONSTERS_CheckMonsterFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return 0;
    return (pData->wMonsterFlags & nFlag) ? 1 : 0;
}
inline bool MONSTERS_GetInfo(D2UnitStrc* pUnit, MonsterInfo_1403DE390* pInfo)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return false;
    *pInfo = pData->tInfo;
    return true;
}
inline GameInfo_1403DE390 SUNIT_GetGameInfo(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameInfo_1403DE390 tInfo;
    tInfo.nDifficulty = pGame->nSlot;
    tInfo.b08 = pGame->b101;
    tInfo.nVersion = pGame->nItemsTxtVersion;
    tInfo.n04 = pGame->dwGameType;
    if (UNITS_GetUnitType(pUnit) == 1 && MONSTERS_CheckMonsterFlag(pUnit, 4))
    {
        MonsterInfo_1403DE390 tOwn;
        if (MONSTERS_GetInfo(pUnit, &tOwn))
            tInfo = tOwn.tGame;
    }
    return tInfo;
}
inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStatList, nStat << 16, reinterpret_cast<StatRecord*>(pRecord));
}
__forceinline D2SkillStrc* SKILLLIST_GetSkill(D2SkillListStrc* pSkills, int nSkillId, int nOwnerGUID)
{
    if (!pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    while (pSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
        pSkill = pSkill->pNextSkill;
    }
    return nullptr;
}
inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    D2_ASSERT(pUnit);
    return SKILLLIST_GetSkill(pUnit->pSkills, nSkillId, nOwnerGUID);
}
// Whether the target already has the state that this skill would give it.
inline bool AITHINK_TargetHasState(D2UnitStrc* pTarget, D2SkillsTxt_140466510* pSkillsTxt)
{
    const int nState = pSkillsTxt->nTargetState;
    return nState && pTarget && sub_0000000140255660(pTarget, nState);
}

// What a hired helper does next: one of its skills by chance, its own attack, or a pause.
// 0x0000000140466510
void sub_0000000140466510(D2GameStrc* pGame, D2UnitStrc* pUnit, short nMonsterId, int nHireId, D2UnitStrc* pTarget, D2SeedStrc* pSeed, short* pParam)
{
    D2MonStatsTxt* pMonStatsTxt = sub_00000001400670E0(pGame->nItemsTxtVersion, nMonsterId);
    if (!pMonStatsTxt)
        return;
    const GameInfo_1403DE390 tInfo = SUNIT_GetGameInfo(pGame, pUnit);
    const int nLevel = STATLIST_UnitGetStatValue(pUnit, 12);
    D2HirelingTxt_140466510* pHireling = sub_000000014026DD20(pGame->nItemsTxtVersion, tInfo.nVersion != 1, nHireId, nLevel);
    if (!pHireling)
        return;
    D2SkillsTxt_140466510* pSkillsTxt;
    int nTotal = pHireling->nDefaultChance;
    int nLevelDiff = nLevel - pHireling->nLevel;
    if (nLevelDiff < 0)
        nLevelDiff = 0;
    {
    int aWeight[6];
    for (int i = 0; i < 6; ++i)
    {
        if (pHireling->nSkill[i] <= 0)
            break;
        if (pHireling->nSkill[i] >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nSkillsTxtRecordCount11B8)
            break;
        const int nSkillId = pHireling->nSkill[i];
        pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
        if (!pSkillsTxt)
            continue;
        aWeight[i] = 0;
        D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
        if (!pSkill)
            continue;
        if (SKILLS_GetSkillLevel(pUnit, pSkill, 1) <= 0)
            continue;
        if (pSkillsTxt->nAiType == 1 && pSkillsTxt->nStateId >= 0)
        {
            const int nStateId = pSkillsTxt->nStateId;
            if (nStateId < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount && !sub_00000001404663C0(pGame, pUnit, pSkillsTxt))
                continue;
        }
        if (pSkillsTxt->nAiType == 2 && AITHINK_TargetHasState(pTarget, pSkillsTxt))
            continue;
        if (nSkillId == 41)
        {
            D2SkillStrc* pOther = SKILLS_GetSkillById(pUnit, nSkillId, -1);
            if (pTarget && UNITS_GetDistanceToOtherUnit(pUnit, pTarget) > SKILLS_GetSkillLevel(pUnit, pOther, 1) / 2 + 4)
                continue;
        }
        nTotal += pHireling->nChance[i] + nLevelDiff * pHireling->nChancePerLvl[i] / 4;
        aWeight[i] = nTotal;
    }
    const int nRoll = SEED_RollLimited(pSeed, nTotal + 1);
    if (nRoll >= pHireling->nDefaultChance)
    {
        int i = 0;
        while (nRoll > aWeight[i] && i < 6)
            ++i;
        if (i < 6 && pHireling->nSkill[i] > 0)
        {
            const long long nIndex = i;
            const int nSkillId = pHireling->nSkill[nIndex];
            D2SkillsTxt_140466510* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
            if (pSkillsTxt->nAiType == 1)
            {
                D2UnitStrc* pMinion = sub_00000001404663C0(pGame, pUnit, pSkillsTxt);
                if (pMinion)
                {
                    AITACTICS_UseSkill(pGame, pUnit, pHireling->nMode[nIndex], nSkillId, pMinion, 0, 0);
                    return;
                }
            }
            if (pSkillsTxt->nFlags24 & 0x20)
            {
                D2GAME_AssignSkill(pUnit, 0, nSkillId, -1);
                sub_00000001403D47E0(pGame, pUnit, 10);
                return;
            }
            AITACTICS_UseSkill(pGame, pUnit, pHireling->nMode[nIndex], nSkillId, pTarget, 0, 0);
            return;
        }
    }
    }
    const bool bInRange = pParam[0] == 1 || UNITS_IsInMeleeRange(pUnit, pTarget, 0, nullptr);
    if (bInRange)
    {
        if (pParam[1] > 0)
        {
            const int nIndex = pParam[1] - 1;
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[nIndex], pMonStatsTxt->nSkill[nIndex], pTarget, 0, 0);
            return;
        }
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, pParam[2], pTarget);
        return;
    }
    sub_00000001403D47E0(pGame, pUnit, 10);
}
