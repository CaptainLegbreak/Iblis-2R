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
    char unk0x107[0x65];
    int nSkillUseCounter;                   // 0x16C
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
    int nState;                             // 0x20
    char unk0x24[0x44];
    D2StatListStrc* pNextList;              // 0x68
    char unk0x70[0x60];
    D2StatListStrc* pLastList;              // 0xD0
    D2StatListStrc* pMyLastList;            // 0xD8
};
struct AiCommand
{
    AiCommand* pNext;                // 0x00
    char unk0x08[0x8];
    int nCommand;                           // 0x10
    int nParam[4];                          // 0x14
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCommands;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
    char unk0x24[0x4];
    unsigned char nField28;                 // 0x28
};
struct D2MonsterDataStrc
{
    void* pMonstatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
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
    char unk0x48[0x4];
    int nFlags4C;                           // 0x4C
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
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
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

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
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

inline D2SkillStrc* SKILLS_GetHighestLevelSkill(D2UnitStrc* pUnit, int nSkillId)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pBest = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nFlags4C == 0)
        {
            if (!pBest)
                pBest = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pBest = pSkill;
            else if (pBest->nOwnerGUID != -1 && pSkill->nSkillLevel > pBest->nSkillLevel)
                pBest = pSkill;
        }
    }
    return pBest;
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
    int y;                                 // 0x1C
    void* pReserved20;                      // 0x20
    void* pReserved28;                      // 0x28
};
void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, ModeChange* pModeChange);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pModeChange, int bSet);   // 0x00000001403E4A40

struct StatList;
struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610

inline int SKILLS_Calc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

struct D2MonStatsTxt
{
    char unk0x00[0x1C4];
    short nSkill1;                           // 0x1C4
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x20];
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
};
struct Record_1401B7560
{
    char unk0x00[0x68];
    short wSrvMissile;                     // 0x68
    char unk0x6A[0x126];
    int aCalcs[4];                          // 0x190
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill1);   // 0x000000014006CD90
struct Game;
struct Unit_1402CAF80;
Unit_1402CAF80* sub_00000001403AF9F0(Game* pGame, Unit_1402CAF80* pOwner, int nSkillId, int nSkillLevel, int nSkillUse, int nMissile, int nX, int y);   // 0x00000001403AF9F0
struct Unit;
struct Owner;
void sub_0000000140281150(Unit* pUnit, Owner* pOwner);   // 0x0000000140281150
int sub_0000000140281FE0(D2UnitStrc* pUnit);   // 0x0000000140281FE0
void sub_00000001402544F0(D2UnitStrc* pUnit, int nStat, int nAmount);   // 0x00000001402544F0
void* Weapon(void* pUnit);   // 0x00000001402826C0
int SKILLS_GetWeaponMasteryBonus(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2SkillStrc* pSkill, int nType);   // 0x00000001402945D0
int sub_000000014042CB20(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int y);   // 0x000000014042CB20
int sub_000000014042D400(void* pGame, void* pSource, D2UnitStrc* pUnit, unsigned char nFlag, unsigned short nArg5);   // 0x000000014042D400
// iblis: differs its result is tested here (test eax, eax after the call), so it returns an int, not void
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x000000014042C5B0

inline void AITACTICS_ChangeModeAndTargetCoordinates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int y)
{
    ModeChange tModeChange;
    sub_00000001403E5120(pUnit, nMode, &tModeChange);
    tModeChange.nX = nX;
    tModeChange.y = y;
    sub_00000001403E4A40(pGame, &tModeChange, 1);
}

inline int D2GAME_GetNextSkillUse(D2GameStrc* pGame)
{
    const int nSkillUse = pGame->nSkillUseCounter == 0x7FFFFFFE ? 1 : pGame->nSkillUseCounter + 1;
    pGame->nSkillUseCounter = nSkillUse;
    return nSkillUse;
}

inline AiCommand* AIGENERAL_GetAiCommand(D2UnitStrc* pUnit, int nCommand)
{
    if (pUnit->dwUnitType != 1)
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

// A guard that a skill set down for a time walks between the two places of its command, sends out the skill's missile once, and dies at the end.
// 0x0000000140488FD0
void sub_0000000140488FD0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    const int nSkillId = pAiTickParam->pMonstatsTxt->nSkill1;
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
    {
        AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
        return;
    }
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkill(pUnit, nSkillId);
    if (!pSkill)
    {
        AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
        return;
    }
    const int nSkillLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);
    if (pAiControl->dwAiParam[0] < 0)
        pAiControl->dwAiParam[0] = pGame->dwGameFrame + SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[3], nSkillId, nSkillLevel);
    if (pAiControl->dwAiParam[0] < pGame->dwGameFrame)
    {
        AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
        return;
    }
    if (!pAiControl->dwAiParam[2] && pSkillsTxt->wSrvMissile >= 0 && pSkillsTxt->wSrvMissile < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nMissilesTxtRecordCount)
    {
        D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
        if (!pOwner)
            pOwner = pUnit;
        const int nSkillUse = D2GAME_GetNextSkillUse(pGame);
        if (D2UnitStrc* pMissile = reinterpret_cast<D2UnitStrc*>(sub_00000001403AF9F0(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit_1402CAF80*>(pOwner), nSkillId, nSkillLevel, nSkillUse, pSkillsTxt->wSrvMissile, UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit))))
        {
            sub_0000000140281150(reinterpret_cast<Unit*>(pMissile), reinterpret_cast<Owner*>(pUnit));
            sub_00000001402544F0(pUnit, 19, sub_0000000140281FE0(pOwner));
            int nBonus = STATLIST_UnitGetStatValue(pOwner, 119, 0);
            if (void* pWeapon = Weapon(pOwner))
                nBonus += SKILLS_GetWeaponMasteryBonus(pOwner, reinterpret_cast<D2UnitStrc*>(pWeapon), nullptr, 0);
            sub_00000001402544F0(pUnit, 119, nBonus);
        }
        pAiControl->dwAiParam[2] = 1;
    }
    AiCommand* pCommand = AIGENERAL_GetAiCommand(pUnit, 11);
    if (!pCommand)
    {
        sub_000000014042C5B0(pGame, pUnit, 3);
        return;
    }
    D2PathInfoStrc* pPathInfo = pUnit->pMonsterData->pPathInfo;
    pPathInfo->nField20 = 15;
    pPathInfo->nField28 = 20;
    if (pAiControl->dwAiParam[1])
    {
        if (sub_000000014042CB20(pGame, pUnit, pCommand->nParam[2], pCommand->nParam[3]))
            return;
        pAiControl->dwAiParam[1] = pAiControl->dwAiParam[1] == 0;
        if (sub_000000014042CB20(pGame, pUnit, pCommand->nParam[0], pCommand->nParam[1]))
            return;
    }
    else
    {
        if (sub_000000014042CB20(pGame, pUnit, pCommand->nParam[0], pCommand->nParam[1]))
            return;
        pAiControl->dwAiParam[1] = pAiControl->dwAiParam[1] == 0;
        if (sub_000000014042CB20(pGame, pUnit, pCommand->nParam[2], pCommand->nParam[3]))
            return;
    }
    if (sub_000000014042D400(pGame, pUnit, AIGENERAL_GetMinionOwner(pUnit), 5, 0))
        return;
    sub_000000014042C5B0(pGame, pUnit, 5);
}
