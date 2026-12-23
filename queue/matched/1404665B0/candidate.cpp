// argument 5 of sub_000000014028FEF0 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2DynamicPathStrc
{
    char p00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct PlayerData_1404665B0
{
    char p000[0x1D8];
    int nTargetId;                          // 0x1D8
    int nTargetType;                        // 0x1DC
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    PlayerData_1404665B0* pPlayerData;              // 0x010
    char p018[0x20];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char p040[0xE4];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x4];
    int dwOwnerGUID;                        // 0x12C
};
struct Record_1401B7560
{
    char p000[0x25];
    unsigned char nFlags25;                 // 0x025
    char p026[0xEC];
    signed char nPetType;                       // 0x112
    char p113;
    int nPetMax;                            // 0x114
    char p118[0x78];
    int dwCalc[4];                          // 0x190
};
struct DataTables_1404665B0
{
    char p0000[0xF98];
    int nMonsterCount;                      // 0x0F98
    char p0F9C[0x364];
    int nPetTypeCount;                      // 0x1300
};
struct DataTablesSlot_1404665B0
{
    DataTables_1404665B0* pTables;       // 0x00
    void* pUnused;                          // 0x08
};
extern DataTablesSlot_1404665B0 g_aDataTables[];   // 0x0000000141E14C40
// iblis: differs the same records under the type names this unit uses
struct D2SummonArgStrc
{
    unsigned long long dwFlags;             // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    short nMonster;                         // 0x10
    short n12;                              // 0x12
    int nAiState;                           // 0x14
    int nMode;                              // 0x18
    int nX;                                 // 0x1C
    int nY;                                 // 0x20
    int nPetType;                           // 0x24
    int nPetMax;                            // 0x28
    int n2C;                                // 0x2C

    D2SummonArgStrc() {}
};
struct Record_14006CAE0
{
    char p000[0x1C4];
    short nSkill;                           // 0x1C4
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
void sub_000000014028FEF0(void* pUnit, int nSkill, int nLevel, int nMode, int nUnused);   // 0x000000014028FEF0
// iblis: differs the body tests both arguments as ints, and this caller passes the level as a whole int
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_00000001403B6880(D2UnitStrc* pUnit, int nArg2, int nArg3, void* pArg4, int* pArg5, int* pArg6, int* pArg7);   // 0x00000001403B6880
// iblis: differs D2UnitStrc is the unit that the definition calls Unit
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x00000001402C1610
D2UnitStrc* sub_00000001403B4DD0(D2GameStrc* pGame, D2SummonArgStrc* pArg);   // 0x00000001403B4DD0
// iblis: differs the same call, with the game, unit and argument types this unit uses
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
// iblis: differs D2UnitStrc is the unit that the definition calls Unit
int sub_000000014045D090(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, int nLevel, int nBonus);   // 0x000000014045D090
// iblis: differs the game and unit types go by the names of this unit
void sub_000000014045C8F0(void* pGame, void* pUnit, void* pPet, int nSkill, int nLevel, int nArg6, int nArg7);   // 0x000000014045C8F0
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760

__forceinline DataTables_1404665B0* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline D2UnitStrc* GetTarget(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}

inline int GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline PlayerData_1404665B0* GetPlayerData(D2UnitStrc* pUnit)
{
    if (GetUnitType(pUnit) != 0)
        return nullptr;
    return pUnit->pPlayerData;
}
inline void SetTargetId(D2UnitStrc* pUnit, int nId)
{
    if (nId != -1 && pUnit->dwUnitType == 0 && pUnit->pPlayerData)
        pUnit->pPlayerData->nTargetId = nId;
}
inline void SetTargetType(D2UnitStrc* pUnit, int nType)
{
    PlayerData_1404665B0* pData = GetPlayerData(pUnit);
    if (pData)
        pData->nTargetType = nType;
}
inline unsigned int GetOwnerId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

// Makes the skill's pet beside the unit, gives it the skill's levels and sets it on the unit's target.
// 0x00000001404665B0
int sub_00000001404665B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkill);
    if (pSkillsTxt)
    {
        int nMode;
        // the fourth argument is never read, and the link removed it
        const int nMonster = sub_00000001403B6880(pUnit, 0, nSkill, reinterpret_cast<void*>(-1), &nMode, nullptr, nullptr);
        if (nMonster < 0)
            return 0;
        const int nSigned = pSkillsTxt->nPetType;
        if (nSigned < 0 || nSigned >= GetTables(pGame->nItemsTxtVersion)->nPetTypeCount)
            return 0;
        const int nType = static_cast<unsigned char>(nSigned);
        const unsigned char nPetType = nType >= GetTables(pGame->nItemsTxtVersion)->nPetTypeCount ? 0 : nType;
        if (pUnit)
            pUnit->dwFlagEx |= 0x40;
        D2SummonArgStrc tArg;
        tArg.dwFlags = 0;
        tArg.n12 = 0;
        tArg.nX = 0;
        tArg.nY = 0;
        tArg.n2C = 0;
        tArg.pOwner = pUnit;
        tArg.nMonster = nMonster;
        tArg.nAiState = 0;
        tArg.nMode = nMode;
        tArg.nPetType = nPetType;
        tArg.nPetMax = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->nPetMax, nSkill, nLevel);
        D2UnitStrc* pPet = sub_00000001403B4DD0(pGame, &tArg);
        if (!pPet)
            return 0;
        pPet->dwFlagEx &= ~4;
        STATLIST_SetUnitStat(pPet, 74, 0, 0);
        const int nCalc = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->dwCalc[1], nSkill, nLevel);
        sub_000000014045D090(pGame, pUnit, pPet, nCalc < 1 ? 1 : nCalc, nLevel);
        sub_000000014045C8F0(pGame, pUnit, pPet, nSkill, nLevel, GetOwnerId(pUnit), 0);
        D2UnitStrc* pTarget = GetTarget(pGame, pUnit);
        if (pTarget)
        {
            SetTargetId(pUnit, pTarget->id);
            SetTargetType(pUnit, GetUnitType(pTarget));
        }
        Record_14006CAE0* pMonStats = sub_000000014006CAE0(pGame->nItemsTxtVersion, nMonster);
        if (pMonStats)
            sub_000000014028FEF0(pPet, pMonStats->nSkill, nLevel, 0, 0);
        return 1;
    }
    return 0;
}
