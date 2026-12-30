#include "D2Assert.h"

struct D2UnitStrc;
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
    char unk0x50[0x10];
    struct D2GameStrc* pGame;               // 0x60
    int dwOwnerGUIDEx;                   // 0x68
    int dwOwnerTypeEx;                     // 0x6C
};
struct D2MonsterDataStrc
{
    D2MonStatsTxt* pMonstatsTxt;            // 0x00
    char unk0x08[0x30 - 0x08];
    D2AiControlStrc* pAiControl;            // 0x30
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
    char unk0x40[0x100 - 0x40];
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
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x28 - 0x08];
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
};
struct D2DataTablesStrc
{
    char unk0x0000[0x11D0];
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
struct D2LevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct Level_14006E900
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    Level_14006E900* data;                  // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
inline int DUNGEON_IsTownLevelId(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return 1;
    }
    return 0;
}
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    return pRoom ? pRoom->data->pLevel->nLevelId : 0;
}
inline int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    return DUNGEON_IsTownLevelId(DUNGEON_GetLevelIdFromRoom(pRoom));
}
inline int AIUTIL_IsInTown(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return 1;
    if (DUNGEON_IsRoomInTown(pRoom))
        return 1;
    return 0;
}
struct D2SkillsTxt
{
    char unk0x00[0x190];
    int nParam[8];                         // 0x190
};
D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nSkillId);   // 0x0000000140067390
// iblis: differs the same object under the type this unit uses
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
inline void AIGENERAL_SetParam(D2AiControlStrc* pAiControl, int nValue)
{
    pAiControl->dwAiParam[1] = nValue;
}
__forceinline void AITACTICS_Neutral(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
}

// Whether a trap has to end: it has no owner, its owner is in town, or it has used up its shots, which its first skill
// sets the first time; each shot counts one down.
// 0x000000014043D170
int sub_000000014043D170(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam, int bShoot)
{
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    if (!pOwner)
    {
        AITACTICS_Neutral(pGame, pUnit);
        return 1;
    }
    if (AIUTIL_IsInTown(pOwner))
    {
        AITACTICS_Neutral(pGame, pUnit);
        return 1;
    }
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    if (pAiControl->dwAiParam[1] < 0)
    {
        const int nSkillId = pAiTickParam->pMonstatsTxt->nSkill[0];
        D2SkillsTxt* pSkillsTxt = sub_0000000140067390(pGame->nVersion, nSkillId);
        if (!pSkillsTxt)
        {
            AITACTICS_Neutral(pGame, pUnit);
            return 1;
        }
        D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkill(pUnit, nSkillId, 0);
        if (!pSkill)
        {
            AITACTICS_Neutral(pGame, pUnit);
            return 1;
        }
        const int nLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);
        int& nShots = pAiTickParam->pAiControl->dwAiParam[1];
        nShots = sub_000000014028D240(pGame->nVersion, pUnit, pSkillsTxt->nParam[3], nSkillId, nLevel);
    }
    if (pAiControl->dwAiParam[1] <= 0)
    {
        AITACTICS_Neutral(pGame, pUnit);
        return 1;
    }
    if (bShoot)
        --pAiControl->dwAiParam[1];
    return 0;
}
