#include "D2Assert.h"

struct D2UnitStrc;
struct StatList;
struct StatRecord;
struct D2ActiveRoomStrc;
struct D2SkillRecordStrc
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillRecordStrc* pSkillsTxt;          // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x34 - 0x10];
    unsigned char nSkillMode;                  // 0x34
    char unk0x35[0x40 - 0x35];
    int nSkillLevel;                        // 0x40
    char unk0x44[0x4C - 0x44];
    int nOwnerGUID;                         // 0x4C
    char unk0x50[4];
    int nCharges;                           // 0x54
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
    char unk0x08[0x18 - 0x08];
    D2SkillStrc* pUsedSkill;                // 0x18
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
    char unk0x58[0x8];
    struct D2GameStrc* pGame;               // 0x60
    int dwOwnerGUIDEx;                   // 0x68
    int dwOwnerTypeEx;                     // 0x6C
};
struct D2MonsterDataStrc
{
    D2MonStatsTxt* pMonstatsTxt;            // 0x00
    char unk0x08[0x30 - 0x08];
    D2AiControlStrc* pAiControl;            // 0x30
    struct D2PathInfoStrc* pPathInfo;       // 0x38
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                          // 0x20
    int nVelocity;                     // 0x24
    unsigned char nMaxDistance;             // 0x28
};
struct AiCommand
{
    AiCommand* pNext;                       // 0x00
    AiCommand* pPrev;                       // 0x08
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
};
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x10 - 0x08];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x38 - 0x30];
    D2PathStrc* pPath;                      // 0x038
    char unk0x40[0x88 - 0x40];
    StatList* stats;                        // 0x88
    char unk0x90[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x124 - 0x108];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    unsigned int dwOwnerGUID;              // 0x12C
    char unk0x130[0x1BD - 0x130];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x65];
    unsigned int nSkillUseCounter;                   // 0x16C
    int frame;                              // 0x170
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x28 - 0x08];
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1128];
    int nMissilesTxtRecordCount;            // 0x1128
    char unk0x112C[0x11D0 - 0x112C];
    int* pClassSkillCounts;                 // 0x11D0
    char unk0x11D8[0x14E0 - 0x11D8];
    int* pLimit_1500;                       // 0x14E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitId, int nUnitType);   // 0x000000014032BC80
int SKILLS_GetBonusSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130
// iblis: differs the same object under the type this unit uses
void SKILLS_AssignSkill(D2UnitStrc* pUnit, int nSkillId, int nLevel, int bRemove, const char* szFile);   // 0x0000000140248F70
// iblis: differs the same object under the type this unit uses
void sub_0000000140249320(D2UnitStrc* pUnit, int nSkillId, unsigned int nOwnerId);   // 0x0000000140249320
// iblis: differs the same object under the type this unit uses
void sub_00000001402493E0(D2UnitStrc* pUnit, int nSkillId, unsigned int nOwnerId);   // 0x00000001402493E0
// iblis: differs the same object under the type this unit uses
int sub_000000014024E600(unsigned char nVersion, int nClassId, int nIndex);   // 0x000000014024E600
// iblis: differs the same object under the type this unit uses
int sub_000000014043E200(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nSkillId);   // 0x000000014043E200
// iblis: differs the same object under the type this unit uses
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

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
inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    return !pUnit ? (unsigned char)0 : pUnit->nItemsTxtVersion;
}

#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))
// The skill's highest level that isn't bound to an item's charges, one of the unit's own before one an item gives.
inline D2SkillStrc* SKILLS_GetHighestLevelSkill(D2UnitStrc* pUnit, const int& nSkillId, int bCharges)
{
    D2_ASSERT(pUnit);
    D2SkillListStrc* pList = pUnit->pSkills;
    if (!pList)
        return nullptr;
    D2SkillStrc* pSkill = pList->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pBest = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && (bCharges || !pSkill->nCharges))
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

inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
        nLevel += SKILLS_GetBonusSkillLevel(pUnit, pSkill, 0);
    return D2_MIN(D2_MAX(nLevel, 0), DATATBLS_GetMaxLevel(UNITS_GetVersion(pUnit), 0));
}

inline D2SkillStrc* SKILLS_GetSkill(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    D2SkillListStrc* pList = pUnit->pSkills;
    if (!pList)
        return nullptr;
    D2SkillStrc* pSkill = pList->pFirstSkill;
    if (!pSkill)
        return nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
    }
    return nullptr;
}
inline int DATATBLS_GetClassSkillCount(unsigned char nVersion, int nClassId)
{
    if (nClassId < 0 || nClassId >= 8)
        return 0;
    return DATATBLS_GetDataTables(nVersion)->pClassSkillCounts[nClassId];
}
inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
    {
        D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
        if (pAiControl && pAiControl->pGame)
            return SUNIT_GetServerUnit(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
    }
    return nullptr;
}
inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}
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
__forceinline void AITACTICS_ChangeModeAndTargetCoordinates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, (SlotState_14038CB80*)&tModeChange);
    tModeChange.x = nX;
    tModeChange.y = nY;
    D2GAME_ModeChange(pGame, &tModeChange, 1);
}
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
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
inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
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
inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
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
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
struct D2SkillsTxt
{
    char unk0x00[0x68];
    short wSrvMissileA;                      // 0x68
    char unk0x6A[0x190 - 0x6A];
    int nParam[8];                          // 0x190
};
D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nSkillId);   // 0x0000000140067390
// iblis: differs the same object under the type this unit uses
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
D2UnitStrc* sub_0000000140363CE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel, int nArg5, int nMissile, int nX, int nY);   // 0x0000000140363CE0
// iblis: differs the same object under the type this unit uses
void sub_000000014023A1B0(D2UnitStrc* pUnit, D2UnitStrc* pOwner);   // 0x000000014023A1B0
// iblis: differs the same object under the type this unit uses
int sub_000000014023B040(D2UnitStrc* pUnit);   // 0x000000014023B040
void sub_000000014020E6B0(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x000000014020E6B0
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
D2UnitStrc* PLAYER_GetWeaponForSkill(D2UnitStrc* pUnit);   // 0x000000014023B720
int SKILLS_GetWeaponMasteryBonus(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2SkillStrc* pSkill, int nType);   // 0x000000014024D610
int sub_00000001403D4D50(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int y);   // 0x00000001403D4D50
int sub_00000001403D5630(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOwner, unsigned char nDistance, unsigned short nFlags);   // 0x00000001403D5630
// iblis: differs the same object under the type this unit uses
__forceinline void AITACTICS_Neutral(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
}
inline unsigned int GAME_GetNextSkillUse(D2GameStrc* pGame)
{
    if (!pGame)
        return 0xFFFFFFFF;
    unsigned int nUse = pGame->nSkillUseCounter + 1;
    if (nUse == 0x7FFFFFFF)
        nUse = 1;
    pGame->nSkillUseCounter = nUse;
    return nUse;
}
inline int DATATBLS_GetMissileCount(unsigned char nVersion)
{
    return DATATBLS_GetDataTables(nVersion)->nMissilesTxtRecordCount;
}
inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(UNITS_GetVersion(pUnit), nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStatList, (nStat << 16) + nLayer, pRecord);
}
inline D2PathInfoStrc* MONSTERS_GetPathInfo(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pPathInfo;
    return nullptr;
}
inline void AITACTICS_SetVelocity(D2UnitStrc* pUnit, int nField20, int nVelocity, unsigned char nMaxDistance)
{
    D2PathInfoStrc* pPathInfo = MONSTERS_GetPathInfo(pUnit);
    if (nField20)
        pPathInfo->nField20 = nField20;
    if (nVelocity)
        pPathInfo->nVelocity = nVelocity;
    if (nMaxDistance)
        pPathInfo->nMaxDistance = nMaxDistance;
}
inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}
inline AiCommand* AIGENERAL_GetAiCommandFromParam(D2UnitStrc* pUnit, int nCommand)
{
    D2AiControlStrc* pAiControl = MONSTERS_GetAiControl(pUnit);
    if (!pAiControl)
        return nullptr;
    if (!pAiControl->pCommands)
        return nullptr;
    AiCommand* pCommand = pAiControl->pCommands->pNext;
    while (pCommand->nCommand != nCommand && pCommand != pAiControl->pCommands)
        pCommand = pCommand->pNext;
    return pCommand->nCommand == nCommand ? pCommand : nullptr;
}

// A blade that flies between the two points its command names until its time is over; the first time it makes the missile
// of its skill, with the owner's hit chance and weapon mastery on itself.
// 0x000000014043D710
void sub_000000014043D710(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    const int nSkillId = pAiTickParam->pMonstatsTxt->nSkill[0];
    D2SkillsTxt* pSkillsTxt = sub_0000000140067390(pGame->nVersion, nSkillId);
    if (!pSkillsTxt)
    {
        AITACTICS_Neutral(pGame, pUnit);
        return;
    }
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkill(pUnit, nSkillId, 0);
    if (!pSkill)
    {
        AITACTICS_Neutral(pGame, pUnit);
        return;
    }
    const int nLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);
    if (pAiControl->dwAiParam[0] < 0)
        pAiControl->dwAiParam[0] = pGame->frame + sub_000000014028D240(pGame->nVersion, pUnit, pSkillsTxt->nParam[3], nSkillId, nLevel);
    if (pAiControl->dwAiParam[0] < pGame->frame)
    {
        AITACTICS_Neutral(pGame, pUnit);
        return;
    }
    if (!pAiControl->dwAiParam[2] && pSkillsTxt->wSrvMissileA >= 0 && pSkillsTxt->wSrvMissileA < DATATBLS_GetMissileCount(pGame->nVersion))
    {
        D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
        if (!pOwner)
            pOwner = pUnit;
        const unsigned int nUse = GAME_GetNextSkillUse(pGame);
        D2UnitStrc* pMissile = sub_0000000140363CE0(pGame, pOwner, nSkillId, nLevel, nUse, pSkillsTxt->wSrvMissileA, CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit));
        if (pMissile)
        {
            sub_000000014023A1B0(pMissile, pUnit);
            const int nAttack = sub_000000014023B040(pOwner);
            sub_000000014020E6B0(pUnit, 19, nAttack);
            int nToHit = STATLIST_UnitGetStatValue(pOwner, 119, 0);
            D2UnitStrc* pWeapon = PLAYER_GetWeaponForSkill(pOwner);
            if (pWeapon)
                nToHit += SKILLS_GetWeaponMasteryBonus(pOwner, pWeapon, nullptr, 0);
            sub_000000014020E6B0(pUnit, 119, nToHit);
        }
        pAiControl->dwAiParam[2] = 1;
    }
    AiCommand* pCommand = AIGENERAL_GetAiCommandFromParam(pUnit, 11);
    if (!pCommand)
    {
        sub_00000001403D47E0(pGame, pUnit, 3);
        return;
    }
    AITACTICS_SetVelocity(pUnit, 15, 0, 20);
    if (pAiControl->dwAiParam[1])
    {
        if (sub_00000001403D4D50(pGame, pUnit, pCommand->n1C, pCommand->n20))
            return;
        pAiControl->dwAiParam[1] = pAiControl->dwAiParam[1] == 0;
        if (sub_00000001403D4D50(pGame, pUnit, pCommand->nTargetType, pCommand->y))
            return;
    }
    else
    {
        if (sub_00000001403D4D50(pGame, pUnit, pCommand->nTargetType, pCommand->y))
            return;
        pAiControl->dwAiParam[1] = pAiControl->dwAiParam[1] == 0;
        if (sub_00000001403D4D50(pGame, pUnit, pCommand->n1C, pCommand->n20))
            return;
    }
    if (sub_00000001403D5630(pGame, pUnit, AIGENERAL_GetMinionOwner(pUnit), 5, 0))
        return;
    sub_00000001403D47E0(pGame, pUnit, 5);
}
