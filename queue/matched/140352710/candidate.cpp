#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2AiControlStrc
{
    char unk0x00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2MonsterDataStrc
{
    char unk0x00[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
};
struct StatList;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x70];
    StatList* stats;                        // 0x88
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x0[0x14E0];
    const int* pLimit_1500;                 // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
struct StatRecord;
StatRecord* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
int BaseStat(StatList*, int, StatRecord*);   // 0x000000014020BB00
inline int STATLIST_GetUnitBaseStat(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    return BaseStat(stats, (nStat << 16) + nLayer, pRecord);
}
struct Unit;
struct Unit_363FA0;
struct D2PetInfo_363FA0
{
    char unk0x00[8];
    int hireling;                           // 0x08
};
struct Record_14026DD20
{
    char unk0x00[0x20];
    int nExpPerLevel;                       // 0x20
};
D2PetInfo_363FA0* sub_0000000140318C20(Unit_363FA0* unit, int guid);   // 0x0000000140318C20
Record_14026DD20* sub_000000014026DD20(unsigned char nType, int bAlt, int nId, int nLevel);   // 0x000000014026DD20
D2UnitStrc* sub_000000014032BC80(D2GameStrc*, int, int);   // 0x000000014032BC80
unsigned int sub_00000001401FBE40(unsigned char version, int cls, int level);   // 0x00000001401FBE40
void SUNITDMG_AddExperienceForPlayer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOldLevel, unsigned int nExperienceGained);   // 0x0000000140351AE0
void SUNITDMG_AddExperienceForHireling(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pHireling, int nLevel, int nExperienceBonus);   // 0x0000000140352060

inline int DATATBLS_GetMaxLevel(unsigned char nVersion, int nClass)
{
    return DATATBLS_GetDataTables(nVersion)->pLimit_1500[nClass];
}
inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (!pUnit->pMonsterData || !pUnit->pMonsterData->pAiControl || !pUnit->pMonsterData->pAiControl->pGame)
        return nullptr;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    return sub_000000014032BC80(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}
inline int MONSTERS_GetHirelingExpForNextLevel(int nLevel, int nExpPerLevel)
{
    return nExpPerLevel * (nLevel + 1) * nLevel * nLevel;
}

inline bool SUNIT_IsLiving(const D2UnitStrc& t)
{
    const int nUnitType = t.dwUnitType;
    if (nUnitType == 0)
        return true;
    return nUnitType == 1;
}

// Gives a player or a hireling the experience that makes it reach a level.
// 0x0000000140352710
void SUNITDMG_SetExperienceForTargetLevel(D2GameStrc* pGame, D2UnitStrc* pUnit, int nTargetLevel)
{
    if (!pUnit || !SUNIT_IsLiving(*pUnit))
        return;
    const int nLevel = STATLIST_GetUnitBaseStat(pUnit, 12, 0);
    if (nTargetLevel <= nLevel)
        return;
    if (pUnit->dwUnitType == 0)
    {
        const int nClassId = pUnit->dwClassId;
        const unsigned int nExperience = STATLIST_GetUnitBaseStat(pUnit, 13, 0);
        const unsigned int nThreshold = sub_00000001401FBE40(pGame->nItemsTxtVersion, nClassId, nTargetLevel);
        if (nThreshold > nExperience)
            SUNITDMG_AddExperienceForPlayer(pGame, pUnit, nLevel, nThreshold - nExperience);
    }
    else if (pUnit->dwUnitType == 1)
    {
        D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
        if (!pOwner || pOwner->dwUnitType != 0 || nLevel >= DATATBLS_GetMaxLevel(pGame->nItemsTxtVersion, 0))
            return;
        D2PetInfo_363FA0* pPetInfo = sub_0000000140318C20(reinterpret_cast<Unit_363FA0*>(pOwner), pUnit->id);
        if (!pPetInfo)
            return;
        Record_14026DD20* pRecord = sub_000000014026DD20(pGame->nItemsTxtVersion, pGame->nItemsTxtVersion != 1, pPetInfo->hireling, nLevel);
        if (!pRecord)
            return;
        const unsigned int nExperience = STATLIST_GetUnitBaseStat(pUnit, 13, 0);
        SUNITDMG_AddExperienceForHireling(pGame, pOwner, pUnit, nLevel, static_cast<unsigned int>((MONSTERS_GetHirelingExpForNextLevel(nTargetLevel, pRecord->nExpPerLevel) - nExperience) * 0.5f + 0.5f));
    }
}
