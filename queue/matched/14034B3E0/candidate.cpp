#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2StatListExStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x20[0xAD0];
    unsigned int aStateBits[8];             // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    char unk0x10[0x78];
    D2StatListExStrc* stats;                // 0x88
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x0[0x298];
    int nFlagCount;                         // 0x298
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
inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (pUnit)
    {
        switch (pUnit->dwUnitType)
        {
        case 0:
        case 1:
        case 3:
            if (nState >= 0 && nState < DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nFlagCount)
            {
                D2StatListExStrc* stats = pUnit->stats;
                if (stats && stats->dwFlags < 0)
                    return (stats->aStateBits[nState / 32] & (1u << (nState % 32))) != 0;
            }
            break;
        }
    }
    return 0;
}

struct Record_1400670E0
{
    char unk0x00[0x32];
    short nBaseId;                          // 0x32
    char unk0x34[0x9];
    unsigned char nFlags3D;                 // 0x3D
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
struct D2DifficultyLevelsTxt
{
    int dwResistPenalty;                    // 0x00
    int dwResistPenaltyClassic;             // 0x04
};
// One attack: who hits whom, and under which rules.
struct D2DamageInfoStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2DifficultyLevelsTxt* pDifficulty;     // 0x08
    D2UnitStrc* pAttacker;                  // 0x10
    D2UnitStrc* pDefender;                  // 0x18
    char unk0x20[0x4];
    int bDefenderIsMonster;                 // 0x24
};
// One kind of damage, and the stats that act on it.
struct D2DamageStatTableStrc
{
    char unk0x00[0x8];
    int nResistStatId;                      // 0x08
    int nMaxResistStatId;                   // 0x0C
};
struct Unit;
int sub_000000014020E750(Unit* unit, int stat, unsigned short layer);   // 0x000000014020E750
int sub_000000014034AFA0(D2DamageInfoStrc* pDamageInfo, D2DamageStatTableStrc* pRecord, int nResist);   // 0x000000014034AFA0
// iblis: differs the same parameters, under the types this unit uses
int sub_000000014034B1B0(D2DamageInfoStrc* pDamageInfo, D2DamageStatTableStrc* pRecord, int nResist);   // 0x000000014034B1B0

inline int STATLIST_GetStat(D2UnitStrc* pUnit, int nStat)
{
    return sub_000000014020E750(reinterpret_cast<Unit*>(pUnit), nStat, 0);
}
inline int D2Min(int a, int b) { return a < b ? a : b; }
inline unsigned int MONSTERS_CheckFlag(const Record_1400670E0* pMonStats, unsigned int nMask)
{
    return pMonStats->nFlags3D & nMask;
}
inline bool MONSTERS_IsUndead(const D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;
    const Record_1400670E0* pMonStats = sub_00000001400670E0(pUnit->nItemsTxtVersion, pUnit->dwClassId);
    if (!pMonStats)
        return false;
    if (MONSTERS_CheckFlag(pMonStats, 8))
        return true;
    return MONSTERS_CheckFlag(pMonStats, 0x10);
}

struct Held
{
    int v;
};
inline int SUNITDMG_GetMaxResist(D2DamageInfoStrc* pDamageInfo, D2DamageStatTableStrc* pRecord)
{
    int nMaxResist = 75;
    if (pRecord->nMaxResistStatId != -1)
        nMaxResist = STATLIST_GetStat(pDamageInfo->pDefender, pRecord->nMaxResistStatId) + 75;
    else if (pRecord->nResistStatId == 36)
        nMaxResist = 50;
    return D2Min(nMaxResist, 95);
}

// What the defender resists of one kind of damage, in percent.
// 0x000000014034B3E0
int SUNITDMG_GetEffectiveResistance(D2DamageInfoStrc* pDamageInfo, D2DamageStatTableStrc* pRecord)
{
    int nResist = 0;
    if (pRecord->nResistStatId != -1)
        nResist = STATLIST_GetStat(pDamageInfo->pDefender, pRecord->nResistStatId);
    nResist = sub_000000014034AFA0(pDamageInfo, pRecord, nResist);
    nResist = sub_000000014034B1B0(pDamageInfo, pRecord, nResist);
    if (!pDamageInfo->bDefenderIsMonster && pRecord->nResistStatId != 36 && pRecord->nResistStatId != 37)
    {
        if (pDamageInfo->pGame->nItemsTxtVersion != 1)
            nResist += pDamageInfo->pDifficulty->dwResistPenalty;
        else
            nResist += pDamageInfo->pDifficulty->dwResistPenaltyClassic;
    }
    if (nResist <= 0)
        return nResist > -100 ? nResist : -100;
    if (!pDamageInfo->bDefenderIsMonster)
    {
        const int nMin = -100;
        nResist = D2Min(nResist > nMin ? nResist : nMin, SUNITDMG_GetMaxResist(pDamageInfo, pRecord));
    }
    if (pRecord->nResistStatId == 36 && STATES_CheckState(pDamageInfo->pAttacker, 47) && MONSTERS_IsUndead(pDamageInfo->pDefender))
        nResist = 0;
    return nResist;
}
