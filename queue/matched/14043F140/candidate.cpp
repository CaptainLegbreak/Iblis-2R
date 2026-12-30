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
inline int AITHINK_GetShadowSkillLevel(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOwner, int nMastery, int nSkillId)
{
    int nLevel = 1;
    if (pOwner)
    {
        D2SkillStrc* pSkill = SKILLS_GetSkill(pOwner, nSkillId, -1);
        if (pSkill)
        {
            nLevel = pSkill->nSkillLevel;
            nLevel = D2_MIN(D2_MAX(nLevel, 0), DATATBLS_GetMaxLevel(UNITS_GetVersion(pOwner), 0));
        }
    }
    const int nResult = nLevel / 2 + nMastery / 2;
    return D2_MIN(D2_MAX(nResult, 1), 24);
}

// Gives an assassin's shadow the owner's skills when it is set up: the first one at level one, then every class skill it
// may use at half the owner's level and half the shadow's own.
// 0x000000014043F140
void sub_000000014043F140(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    pAiControl->dwAiParam[0] = 0;
    pAiControl->dwAiParam[1] = 0;
    pAiControl->dwAiParam[2] = 1;
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    if (!pOwner || pOwner->dwUnitType != 0)
        return;
    D2SkillStrc* pMastery = SKILLS_GetHighestLevelSkill(pOwner, pAiTickParam->pMonstatsTxt->wAiParam[7][0], 0);
    if (pMastery)
        pAiControl->dwAiParam[2] = SKILLS_GetSkillLevel(pOwner, pMastery, 1);
    const int nMastery = pAiControl->dwAiParam[2];
    int nSkillId = 0;
    int nLevel = 1;
    if (!SKILLS_GetSkill(pUnit, nSkillId, -1))
        SKILLS_AssignSkill(pUnit, nSkillId, nLevel, 0, 0);   // the file name, which the callee never reads; what the original passed is not kept
    sub_0000000140249320(pUnit, 0, -1);
    sub_00000001402493E0(pUnit, 0, -1);
    for (int i = 0; i < DATATBLS_GetClassSkillCount(pGame->nVersion, pOwner->dwClassId); ++i)
    {
        nSkillId = sub_000000014024E600(pGame->nVersion, pOwner->dwClassId, i);
        if (!sub_000000014043E200(pGame, pOwner, pUnit, nSkillId))
            continue;
        nLevel = AITHINK_GetShadowSkillLevel(pGame, pUnit, pOwner, nMastery, nSkillId);
        SKILLS_AssignSkill(pUnit, nSkillId, nLevel, 0, 0);   // the file name, which the callee never reads; what the original passed is not kept
    }
}
