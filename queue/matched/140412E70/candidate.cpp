#include "D2Assert.h"
#include <cstring>

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2ClientStrc;
struct D2MonsterRegionStrc
{
    char p000[0x2C8];
    int nUniques;                           // 0x2C8
};
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0xC9];
    D2MonsterRegionStrc* pMonReg[137]; // 0x1D0
};
struct D2DynamicPathStrc
{
    char p000[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2AiControlStrc
{
    char p00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2MonsterDataStrc
{
    char p00[0x1A];
    unsigned short nTypeFlags;              // 0x1A
    char p1C[0x4];
    unsigned char nUMods[9];                // 0x20
    char p29[0x7];
    D2AiControlStrc* pAiControl;            // 0x30
    char p38[0x34];
    int nOwnerIndex;                        // 0x6C
    unsigned short nFlags;                  // 0x70
};
struct D2PlayerDataStrc
{
    char p00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    union
    {
        D2MonsterDataStrc* pMonsterData;
        D2PlayerDataStrc* pPlayerData;
    };                                      // 0x010
    char p018[0x20];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char p040[0xE4];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
    char p134[0x89];
    unsigned char tableIndex;               // 0x1BD
};
struct Record_1401B7560
{
    char p000[0x24];
    unsigned char nFlags[4];                // 0x024
    char p028[0xE8];
    short n110;                             // 0x110
    unsigned char nPetType;                 // 0x112
    unsigned char n113;                     // 0x113
    int nPetMax;                            // 0x114
};
struct Record_1400670E0
{
    char p00[0x68];
    short nVelocity;                              // 0x68
};
struct D2DataTablesStrc
{
    char p000[0xF60];
    int nMonsterCount;                      // 0xF98
    char pF64[0x37C];
    int nPetTypeCount;                      // 0x1300
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2SummonArgStrc
{
    int dwFlags;                            // 0x00
    int unk0x04;                            // 0x04
    D2UnitStrc* pOwner;                     // 0x08
    short nMonster;                         // 0x10
    short n12;                              // 0x12
    int nAiState;                           // 0x14
    int nMode;                              // 0x18
    D2CoordStrc tPos;                       // 0x1C
    int nPetType;                           // 0x24
    int nPetMax;                            // 0x28
    int n2C;                                // 0x2C
};
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
bool SKILLS_CheckUsedSkillTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill);   // 0x0000000140366730
int sub_000000014032E420(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bCheckHostile);   // 0x000000014032E420
int sub_000000014023D560(D2UnitStrc* pUnit);   // 0x000000014023D560
int sub_000000014024D2D0(D2UnitStrc* pUnit, int bIncludeDead);   // 0x000000014024D2D0
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x000000014028D240
// noalias: the link had this function's body and knew that it neither keeps nor changes the record it gets
__declspec(noalias) D2UnitStrc* sub_00000001403690A0(D2GameStrc* pGame, D2SummonArgStrc* pArg);   // 0x00000001403690A0
void sub_0000000140412DF0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, int nSkill, int nLevel, int nOwnerGUID);   // 0x0000000140412DF0
// iblis: differs the same object under the type this unit uses
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x000000014020F240
void sub_00000001403D79D0(D2UnitStrc* pSource, D2UnitStrc* pTarget, bool bUnused, bool bArg4);   // 0x00000001403D79D0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_00000001403DAC10(D2UnitStrc* pUnit);   // 0x00000001403DAC10
void sub_00000001403DACD0(D2UnitStrc* pUnit);   // 0x00000001403DACD0
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014032BC80
void sub_00000001402EF360(D2UnitStrc* pUnit);   // 0x00000001402EF360
void sub_00000001402EF1F0(D2UnitStrc* pUnit);   // 0x00000001402EF1F0
void sub_00000001401F79B0(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x00000001401F79B0
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0
void SCMD_SendUnitLifeAndPositionUpdate(D2ClientStrc* pClient, D2UnitStrc* pUnit);   // 0x0000000140311970
void sub_00000001403EAB20(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x00000001403EAB20

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline void UNITS_SetFlagEx(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->dwFlagEx |= nFlag;
}

inline D2DynamicPathStrc* GetPath(D2UnitStrc* pUnit)
{
    return pUnit->pDynamicPath;
}

inline D2UnitStrc* GetPathTarget(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit)
{
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}

inline D2UnitStrc* PATH_GetTarget(D2DynamicPathStrc* pPath)
{
    if (!pPath)
        return nullptr;
    return pPath->pTargetUnit;
}

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2UnitStrc* pTarget = PATH_GetTarget(pUnit->pDynamicPath);
    if (pTarget == pUnit)
        return nullptr;
    return pTarget;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline D2MonsterDataStrc* MONSTERS_GetData(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    return pUnit->pMonsterData;
}

inline unsigned char* MONSTERS_GetUMods(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return nullptr;
    return pData->nUMods;
}

inline void MONSTERS_SetTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag, bool bSet)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return;
    if (bSet)
        pData->nTypeFlags |= nFlag;
    else
        pData->nTypeFlags &= ~nFlag;
}

inline bool MONSTERS_CheckTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return false;
    if (pData->nTypeFlags & nFlag)
        return true;
    return false;
}

inline int MONSTERS_CheckMonsterFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return 0;
    return (pData->nFlags & nFlag) ? 1 : 0;
}

inline void MONSTERS_SetMonsterFlag(D2UnitStrc* pUnit, unsigned short nFlag, int bSet)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return;
    if (bSet)
        pData->nFlags |= nFlag;
    else
        pData->nFlags &= ~nFlag;
}

inline int MONSTERS_GetLevelId(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return 0;
    return pData->nOwnerIndex;
}

inline D2MonsterRegionStrc* MONSTERREGION_Get(D2MonsterRegionStrc** ppRegions, int nLevelId)
{
    return ppRegions[nLevelId];
}

__forceinline void MONSTERUNIQUE_SetUnique(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return;
    if (!MONSTERS_CheckMonsterFlag(pUnit, 2))
    {
        D2MonsterRegionStrc* pRegion = MONSTERREGION_Get(pGame->pMonReg, MONSTERS_GetLevelId(pUnit));
        if (pRegion && !MONSTERS_CheckTypeFlag(pUnit, 8) && STATLIST_GetUnitAlignment(pUnit) != 2)
            pRegion->nUniques = pRegion->nUniques + 1;
    }
    MONSTERS_SetTypeFlag(pUnit, 8, 1);
}

inline void MONSTERUNIQUE_SetStates(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pUnused, D2UnitStrc* pUnit)
{
    sub_00000001403DAC10(pUnit);
    sub_00000001403DACD0(pUnit);
}

__forceinline void MONSTERUNIQUE_CopyMods(D2GameStrc* pGame, D2UnitStrc* pTarget, D2UnitStrc* pSource)
{
    if (!pTarget || UNITS_GetUnitType(pTarget) != 1)
        return;
    if (!pSource || UNITS_GetUnitType(pSource) != 1)
        return;
    unsigned char* pTargetMods = MONSTERS_GetUMods(pTarget);
    unsigned char* pSourceMods = MONSTERS_GetUMods(pSource);
    if (!pTargetMods || !pSourceMods)
        return;
    MONSTERS_SetTypeFlag(pTarget, 1, true);
    MONSTERUNIQUE_SetUnique(pGame, pTarget);
    // the third argument is never read and the link removed it; the Debug program passes false
    sub_00000001403D79D0(pSource, pTarget, false, false);
    MONSTERUNIQUE_SetStates(pGame, UNITS_GetRoom(pTarget), nullptr, pTarget);
    UNITS_SetFlagEx(pTarget, 0x800);
    MONSTERS_SetMonsterFlag(pTarget, 1, 1);
}

inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData && pUnit->pMonsterData->pAiControl)
    {
        D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
        if (pAiControl->pGame)
            return sub_000000014032BC80(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
    }
    return nullptr;
}

inline void AIGENERAL_LeaveOwner(D2UnitStrc* pUnit)
{
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    if (pOwner && pOwner->dwUnitType == 1)
    {
        if (pOwner == pUnit)
            sub_00000001402EF360(pUnit);
        else
            sub_00000001402EF1F0(pUnit);
    }
}

inline D2ClientStrc* GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// Summons a golem or raises a corpse as the caster's pet: a skill that takes a corpse checks it, hands its modifiers to the pet and
// takes it out of the game.
// 0x0000000140412E70
int sub_0000000140412E70(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    UNITS_SetFlagEx(pUnit, 0x40);
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkill);
    if (!nSkill)
        return 0;
    if (pSkillsTxt->n110 < 0 || pSkillsTxt->n110 >= GetTables(pGame->nItemsTxtVersion)->nMonsterCount)
        return 0;
    const bool bCorpse = (pSkillsTxt->nFlags[2] & 0x10) && (pSkillsTxt->nFlags[3] & 1);
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (bCorpse)
    {
        if (!pTarget)
            return 0;
        if (UNITS_GetUnitType(pTarget) != 1)
            return 0;
        if (!SKILLS_CheckUsedSkillTarget(pGame, pUnit, nSkill))
            return 0;
        if (!sub_000000014032E420(pGame, pUnit, pTarget, true))
            return 0;
        if (!sub_000000014023D560(pTarget))
            return 0;
        if (!sub_000000014024D2D0(pTarget, 1))
            return 0;
        if (!sub_00000001400670E0(pTarget->tableIndex, static_cast<short>(pTarget->dwClassId))->nVelocity)
            return 0;
    }
    unsigned char nPetType = pSkillsTxt->nPetType;
    if (nPetType < 0 || nPetType >= GetTables(pGame->nItemsTxtVersion)->nPetTypeCount)
        nPetType = 0;
    unsigned char nMode = pSkillsTxt->n113;
    if (nMode < 0 || nMode >= 16)
        nMode = 1;
    D2SummonArgStrc tArg = {};
    tArg.dwFlags = 0;
    tArg.pOwner = pUnit;
    tArg.nMonster = pSkillsTxt->n110;
    tArg.nAiState = 0;
    tArg.nMode = nMode;
    tArg.nPetType = nPetType;
    tArg.nPetMax = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->nPetMax, nSkill, nLevel);
    D2UnitStrc* pPet = sub_00000001403690A0(pGame, &tArg);
    if (!pPet)
        return 0;
    sub_0000000140412DF0(pGame, pUnit, pPet, nSkill, nLevel, pUnit->dwOwnerGUID);
    if (bCorpse)
    {
        MONSTERUNIQUE_CopyMods(pGame, pPet, pTarget);
        if (UNITS_GetUnitType(pTarget) == 1)
            AIGENERAL_LeaveOwner(pTarget);
        const int nUnitId = UNITS_GetUnitId(pTarget);
        const int nUnitType = UNITS_GetUnitType(pTarget);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTarget);
        sub_00000001401F79B0(pRoom, nUnitType, nUnitId);
        Remove(pGame, pTarget);
    }
    SCMD_SendUnitLifeAndPositionUpdate(GetClient(pUnit), pPet);
    // the third argument is never read and the link removed it, so its value here is not known
    sub_00000001403EAB20(pGame, pPet, nullptr, pUnit->nNode);
    return 1;
}
