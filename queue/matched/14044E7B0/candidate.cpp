#include "D2Assert.h"

struct D2StatListStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
};

struct Record_1401B7560
{
    char _unk0x00[0x74];
    short wAuraStat[6];                     // 0x74
    char _unk0x80[0x88 - 0x80];
    int dwAuraStatCalc[6];                  // 0x88
    char _unk0xA0[0xBA - 0xA0];
    short nPassiveStat[14];                 // 0xBA
    char _unk0xD6[0xD8 - 0xD6];
    int dwPassiveCalc[14];                  // 0xD8
    char _unk0x110[0x138 - 0x110];
    int dwSumUModCalc;                      // 0x138
    char _unk0x13C[0x1B8 - 0x13C];
    int dwParam[2];                         // 0x1B8
};

struct D2DataTablesStrc
{
    char _unk0x00[0x1298];
    int nItemStatCostTxtRecordCount;        // 0x1298
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256210
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001402C1610
int STATLIST_SetStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254220
// iblis: differs the same object, seen through the types this unit names
void sub_00000001403DCF30(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nUMod, int bUnique);   // 0x00000001403DCF30

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
    {
        return 0;
    }

    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
        {
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        }
        return nMultiplier * (nValue / nDivisor);
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
        {
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        }
        return nValue * (nMultiplier / nDivisor);
    }

    return nValue * nMultiplier / nDivisor;
}

inline int SKILLDESC_GetSkillParamOne(unsigned char nDataSet, int nSkillId)
{
    Record_1401B7560* pSkillsTxtRecord = sub_000000014006CD90(nDataSet, nSkillId);
    return !pSkillsTxtRecord ? 0 : pSkillsTxtRecord->dwParam[0];
}

// Gives a summoned pet the life and the stats its skill's level calls for, and the unique modifier the skill names.
// After Iblis-Codex's SKILLS_ScaleSummonedPetStats.
// 0x000000014044E7B0
void SKILLS_ScaleSummonedPetStats(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, Record_1401B7560* pSkillsTxtRecord, int nSkillId, int nSkillLevel)
{
    if (nSkillLevel < 1)
    {
        return;
    }

    const int nParam = SKILLDESC_GetSkillParamOne(pGame->nDataSet, nSkillId);
    const int nMultiplier = (nSkillLevel - 1) * nParam;
    int nHp = STATLIST_GetMaxLifeFromUnit(pPet);
    nHp += DATATBLS_ApplyRatio(nHp, nMultiplier, 100);
    STATLIST_SetUnitStat(pPet, 7, nHp, 0);
    STATLIST_SetUnitStat(pPet, 6, nHp, 0);

    D2StatListStrc* pStatList = AllocState(0, 0, !pPet ? 6 : pPet->dwUnitType, !pPet ? 0xFFFFFFFF : pPet->dwUnitId);
    if (!pStatList)
    {
        return;
    }

    Merge(pPet, pStatList, 1);

    for (int i = 0; i < 6; ++i)
    {
        if (pSkillsTxtRecord->wAuraStat[i] >= 0 && pSkillsTxtRecord->wAuraStat[i] < DATATBLS_GetDataTables(pGame->nDataSet)->nItemStatCostTxtRecordCount)
        {
            const int nValue = sub_00000001402C1610(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraStatCalc[i], nSkillId, nSkillLevel);
            STATLIST_SetStatValue(pGame->nDataSet, pStatList, pSkillsTxtRecord->wAuraStat[i], nValue, 0);
        }
    }

    for (int i = 0; i < 14; ++i)
    {
        if (pSkillsTxtRecord->nPassiveStat[i] >= 0 && pSkillsTxtRecord->nPassiveStat[i] < DATATBLS_GetDataTables(pGame->nDataSet)->nItemStatCostTxtRecordCount)
        {
            const int nValue = sub_00000001402C1610(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwPassiveCalc[i], nSkillId, nSkillLevel);
            STATLIST_SetStatValue(pGame->nDataSet, pStatList, pSkillsTxtRecord->nPassiveStat[i], nValue, 0);
        }
    }

    const int nUMod = sub_00000001402C1610(pGame->nDataSet, pPet, pSkillsTxtRecord->dwSumUModCalc, nSkillId, nSkillLevel);
    if (nUMod > 0 && nUMod < 45)
    {
        sub_00000001403DCF30(pGame, pPet, static_cast<unsigned char>(nUMod), 1);
    }
}
