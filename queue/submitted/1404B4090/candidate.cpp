#include "D2Assert.h"
struct D2MonsterDataStrc
{
    char unk0x00[0x74];
    int nOwnerIndex;                        // 0x74
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x28
};
struct D2MonRegDataStrc
{
    short nMonHcIdx;                        // 0x00
    char unk0x02[0x34 - 0x02];
};
struct D2MonsterRegionStrc
{
    char unk0x00[0x1C];
    unsigned char nMonCount;                // 0x1C
    char unk0x1D[0x20 - 0x1D];
    D2MonRegDataStrc pMonData[13];          // 0x20
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x1D0 - 0x107];
    D2MonsterRegionStrc* pMonReg[256];      // 0x1D0
};
struct D2DataTablesStrc
{
    char unk0x000[0xF98];
    int nMonStatsTxtRecordCount;            // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct Record_14006CAE0
{
    char unk0x00[0x3E];
    unsigned char nFlags3E;                 // 0x3E
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int MONSTERS_ValidateMonsterId(unsigned char nVersion, int nId)
{
    return nId >= 0 && nId < DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount ? nId : -1;
}
__forceinline Record_14006CAE0* DATATBLS_GetMonStatsTxtRecord(unsigned char nVersion, int nId)
{
    if (nId < 0 || nId >= DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount)
        return nullptr;
    return sub_000000014006CAE0(nVersion, nId);
}
__forceinline int MONSTERS_HasFlag20(unsigned char nVersion, int nId)
{
    Record_14006CAE0* pRecord = DATATBLS_GetMonStatsTxtRecord(nVersion, nId);
    if (!pRecord)
        return 0;
    return pRecord->nFlags3E & 0x20;
}
inline D2MonsterRegionStrc* GetRegion(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    int nLevelId = 0;
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        nLevelId = pUnit->pMonsterData->nOwnerIndex;
    return pGame->pMonReg[nLevelId];
}
inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    unsigned long long nSeed = 0x6AC690C5ull * pUnit->pSeed.nLowSeed + pUnit->pSeed.nHighSeed;
    pUnit->pSeed.nLowSeed = (unsigned int)nSeed;
    pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32);
    return (unsigned int)nSeed;
}
inline unsigned int AI_RollLimited(D2UnitStrc* pUnit, int nMax)
{
    D2_ASSERT(pUnit);
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return AI_RollUnitSeed(pUnit) % (unsigned int)nMax;
    return AI_RollUnitSeed(pUnit) & (nMax - 1);
}
// Picks which monster to raise: a random one of the unit's area that may be raised, else the first such, else class 496.
// 0x00000001404B4090
bool sub_00000001404B4090(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pMonsterId)
{
    *pMonsterId = MONSTERS_ValidateMonsterId(pGame->nVersion, 453);
    D2MonsterRegionStrc* pMonsterRegion = GetRegion(pGame, pUnit);
    D2_ASSERT(pUnit);
    const int nIndex = AI_RollLimited(pUnit, pMonsterRegion->nMonCount);
    const int nMonsterId = pMonsterRegion->pMonData[nIndex].nMonHcIdx;
    if (MONSTERS_HasFlag20(pGame->nVersion, nMonsterId))
    {
        *pMonsterId = nMonsterId;
        return 1;
    }
    for (int i = 0; i < pMonsterRegion->nMonCount; ++i)
    {
        const int nId = pMonsterRegion->pMonData[i].nMonHcIdx;
        if (MONSTERS_HasFlag20(pGame->nVersion, nId))
        {
            *pMonsterId = nId;
            return 1;
        }
    }
    *pMonsterId = MONSTERS_ValidateMonsterId(pGame->nVersion, 496);
    return 1;
}
