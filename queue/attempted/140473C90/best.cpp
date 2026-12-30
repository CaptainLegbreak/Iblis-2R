#include "D2Assert.h"
struct D2DataTablesStrc
{
    char unk0x00[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct D2UnitLevelSettingsStrc
{
    unsigned char nDifficulty;              // 0x00
    int nField04;                           // 0x04
    unsigned char nField08;                 // 0x08
    unsigned char nDataSet;                 // 0x09
};
struct D2MonsterLevelOverrideStrc
{
    D2UnitLevelSettingsStrc tSettings;      // 0x00
    int nLevel;                             // 0x0C
};
struct D2MonsterDataStrc
{
    char pad00[0x70];
    unsigned short wSummonerFlag;           // 0x70
    char pad72[6];
    D2MonsterLevelOverrideStrc tOverride;   // 0x78
};
struct D2StatListStrc
{
    char pad000[0x1C];
    int dwFlags;                            // 0x01C
    char pad020[0xAD0];
    unsigned int aStates[8];                // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char pad004[0xC];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char pad018[0x70];
    D2StatListStrc* stats;                  // 0x088
    char pad090[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2GameStrc
{
    char pad000[0x101];
    unsigned char nField101;                // 0x101
    char pad102[2];
    unsigned char nDifficulty;              // 0x104
    char pad105;
    unsigned char nVersion;                 // 0x106
    char pad107;
    int nField108;                          // 0x108
};
int sub_000000014023A4B0(D2UnitStrc* pUnit);   // 0x000000014023A4B0
int sub_0000000140473BA0(int* pChances, int nChances, D2UnitStrc* pUnit);   // 0x0000000140473BA0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (nState >= DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStatesTxtRecordCount)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList || pStatList->dwFlags >= 0)
        return 0;
    return pStatList->aStates[nState >> 5] & (1u << (nState & 31));
}
// States belong to players, monsters and missiles only.
inline int UNITS_HasState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    return STATES_CheckState(pUnit, nState);
}
inline D2MonsterDataStrc* GetMonsterData(D2UnitStrc* pUnit)
{
    return pUnit && pUnit->dwUnitType == 1 ? pUnit->pMonsterData : nullptr;
}
inline int TestSummonerFlag(D2UnitStrc* pUnit, unsigned short wFlag)
{
    D2MonsterDataStrc* pData = GetMonsterData(pUnit);
    if (!pData)
        return 0;
    if (pData->wSummonerFlag & wFlag)
        return 1;
    return 0;
}
inline bool GetOverride(D2UnitStrc* pUnit, D2MonsterLevelOverrideStrc* pOverride)
{
    D2MonsterDataStrc* pData = GetMonsterData(pUnit);
    if (pData)
    {
        *pOverride = pData->tOverride;
        return true;
    }
    return false;
}
inline int GetUnitType(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
inline D2UnitLevelSettingsStrc GetSettings(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2UnitLevelSettingsStrc tSettings;
    tSettings.nDifficulty = pGame->nDifficulty;
    tSettings.nField08 = pGame->nField101;
    tSettings.nDataSet = pGame->nVersion;
    tSettings.nField04 = pGame->nField108;
    if (GetUnitType(pUnit) == 1 && TestSummonerFlag(pUnit, 4))
    {
        D2MonsterLevelOverrideStrc tOverride;
        if (GetOverride(pUnit, &tOverride))
            tSettings = tOverride.tSettings;
    }
    return tSettings;
}

struct Chances_140473C90
{
    int a00; int a01; int a02; int a03;     // 0x00
    int a04; int a05; int a06; int a07;     // 0x10
    int a08; int a09; int a10; int a11;     // 0x20
    int a12; int a13; int a14; int a15;     // 0x30
};
// Baal picks what to do next in a melee: the chances shift with the difficulty, with the life of both and with what he can use now.
// 0x0000000140473C90
int AIBAAL_RollMeleeAiParam(D2GameStrc* pGame, void* pArg2, D2UnitStrc* pBaal, D2UnitStrc* pTarget, int nArg5, int bCanCast)
{
    const Chances_140473C90 tBase = { 0, 50, 0, 0, 0, 0, 0, 0, 20, 30, 150, 10, 10, 70, 40, 0 };
    Chances_140473C90 tChances = tBase;
    const D2UnitLevelSettingsStrc tSettings = GetSettings(pGame, pBaal);
    if (!tSettings.nDifficulty)
    {
        tChances.a01 += 25;
        tChances.a13 = 45;
    }
    if (sub_000000014023A4B0(pTarget) < 33)
        tChances.a10 += 50;
    tChances.a01 = 100 - sub_000000014023A4B0(pBaal) + tChances.a01;
    if (UNITS_HasState(pTarget, 11))
    {
        tChances.a08 = 0;
        tChances.a13 = 0;
        tChances.a11 = 0;
    }
    if (!bCanCast)
    {
        tChances.a11 = 0;
        tChances.a13 = 0;
        tChances.a12 = 0;
    }
    return sub_0000000140473BA0(&tChances.a00, 16, pBaal);
}
