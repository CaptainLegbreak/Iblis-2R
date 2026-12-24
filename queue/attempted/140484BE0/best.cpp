#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0xB10];
    unsigned int aStateBits[1];             // 0xB30
};
struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x28];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
    D2SkillStrc* pLeftSkill;                // 0x08
    D2SkillStrc* pRightSkill;               // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0x80];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0xB5];
    unsigned char nDataSet;                 // 0x1BD
};
// The part of a monster's AI data that holds its chance to hit, one byte for each difficulty.
struct D2AiChanceStrc
{
    char unk0x00[0x8D];
    unsigned char nToHit[3];                // 0x8D
};
struct D2AiContextStrc
{
    char unk0x00[0x28];
    D2AiChanceStrc* pChances;               // 0x28
    char unk0x30[0xC];
    unsigned char nDifficulty;              // 0x3C
};
struct D2AiPointStrc
{
    char unk0x00[0x14];
    int nX;                                 // 0x14
    int nY;                                 // 0x18
};
struct Record_14006CAE0
{
    char unk0x00[0x89];
    unsigned char nThreat;                  // 0x89
};
struct Record_1401B7560
{
    char unk0x00[0x230];
    unsigned char nThreat;                  // 0x230
};
struct D2DataTablesStrc
{
    char unk0x0000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
    char unk0x02D4[0x122C];
    int* pLimit_1500;                       // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct StatList;
struct StatRecord;
struct Unit;
struct Game_140291B00;
struct Entry_140291B00;
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
int sub_0000000140281450(D2UnitStrc* pUnit);   // 0x0000000140281450
int sub_0000000140282EB0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMask);   // 0x0000000140282EB0
int sub_0000000140283680(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x0000000140283680
int sub_0000000140292180(Game_140291B00* pUnit, Entry_140291B00* pSkill, int nFlags);   // 0x0000000140292180
int sub_000000014039FE00(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014039FE00
int sub_0000000140413240(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413240
int sub_0000000140415BD0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nToHit);   // 0x0000000140415BD0

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

__forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

inline bool UNITS_CanHaveStates(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        return true;
    default:
        return false;
    }
}

inline int STATES_CheckState(D2UnitStrc* pUnit, const int& nState)
{
    if (!pUnit || !UNITS_CanHaveStates(pUnit))
        return 0;
    if (nState >= DATATBLS_GetDataTables(pUnit->nDataSet)->nStatesTxtRecordCount)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList || pStatList->dwFlags >= 0)
        return 0;
    return pStatList->aStateBits[nState >> 5] & (1u << (nState & 31));
}

inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
        nLevel += sub_0000000140292180(reinterpret_cast<Game_140291B00*>(pUnit), reinterpret_cast<Entry_140291B00*>(pSkill), 0);
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nDataSet));
}

inline D2SkillStrc* UNITS_GetLeftSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills->pLeftSkill;
}

inline D2SkillStrc* UNITS_GetRightSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills->pRightSkill;
}

// What a target is worth to a monster that looks for one: how weak it is, what it can do and how near it stands.
// 0x0000000140484BE0
int sub_0000000140484BE0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiContextStrc* pContext, D2UnitStrc* pTarget, D2AiPointStrc* pPoint)
{
    const int bInMelee = sub_0000000140283680(pUnit, pTarget, 0, nullptr);
    int nPointBonus = 0;
    if (pPoint && sub_0000000140413240(pUnit, pPoint->nX, pPoint->nY) > 85 && sub_0000000140413240(pTarget, pPoint->nX, pPoint->nY) < 85)
        nPointBonus = 100;
    const int nDamageResist = STATLIST_UnitGetStatValue(pTarget, 36, 0);
    const int nFireResist = STATLIST_UnitGetStatValue(pTarget, 39, 0);
    const int nLightResist = STATLIST_UnitGetStatValue(pTarget, 41, 0);
    const int nMagicResist = STATLIST_UnitGetStatValue(pTarget, 37, 0);
    int nColdResist = 0;
    if (bInMelee)
        nColdResist = STATLIST_UnitGetStatValue(pTarget, 43, 0);
    const int nResist = (nFireResist + nLightResist + nColdResist + 4 * (nDamageResist + 2 * nMagicResist)) / 15;
    const int nMaxDamage = STATLIST_UnitGetStatValue(pTarget, 22, 0);
    const int nFireDamage = STATLIST_UnitGetStatValue(pTarget, 49, 0);
    const int nLightDamage = STATLIST_UnitGetStatValue(pTarget, 51, 0);
    const int nMagicDamage = STATLIST_UnitGetStatValue(pTarget, 53, 0);
    const int nColdDamage = STATLIST_UnitGetStatValue(pTarget, 55, 0);
    const int nPoisonDamage = STATLIST_UnitGetStatValue(pTarget, 58, 0) >> 8;
    int nDamage = (nMaxDamage + nFireDamage + nLightDamage + nMagicDamage + nColdDamage + nPoisonDamage) / 2;
    int nToHit = 50;
    if (pContext)
    {
        const int nOwnToHit = pContext->pChances->nToHit[pContext->nDifficulty];
        if (nOwnToHit)
            nToHit = nOwnToHit;
    }
    int nChance = sub_0000000140415BD0(pUnit, pTarget, nToHit);
    nChance = nChance < 1 ? 1 : nChance;
    nDamage = DATATBLS_ApplyRatio(nDamage, nChance, 100);
    int nReturned = sub_000000014039FE00(pGame, pUnit, pTarget);
    nReturned = DATATBLS_ApplyRatio(nReturned, nChance, 100);
    const int bState = STATES_CheckState(pTarget, 11);
    int nWeakBonus = 0;
    if (sub_0000000140281450(pTarget) < 20)
        nWeakBonus = 300;
    int nLeftLevel, nRightLevel;
    nLeftLevel = nRightLevel = 0;
    unsigned char nLeftThreat, nRightThreat;
    nLeftThreat = nRightThreat = 0;
    if (D2SkillStrc* pLeftSkill = UNITS_GetLeftSkill(pTarget))
    {
        nLeftLevel = SKILLS_GetSkillLevel(pTarget, pLeftSkill, 1);
        nLeftThreat = sub_000000014006CD90(pGame->nItemsTxtVersion, pLeftSkill->pSkillsTxt->nSkillId)->nThreat;
    }
    if (D2SkillStrc* pRightSkill = UNITS_GetRightSkill(pTarget))
    {
        nRightLevel = SKILLS_GetSkillLevel(pTarget, pRightSkill, 1);
        nRightThreat = sub_000000014006CD90(pGame->nItemsTxtVersion, pRightSkill->pSkillsTxt->nSkillId)->nThreat;
    }
    const int nSkillThreat = (nRightThreat * nRightLevel + nLeftThreat * nLeftLevel) / 4;
    int nReachBonus = 0;
    if (bInMelee)
        nReachBonus = 100;
    else if (!sub_0000000140282EB0(pUnit, pTarget, 4))
        nReachBonus = 75;
    if (pTarget->dwUnitType == 1)
    {
        Record_14006CAE0* pMonstatsTxt = sub_000000014006CAE0(pGame->nItemsTxtVersion, pTarget->dwClassId);
        if (!pMonstatsTxt || pMonstatsTxt->nThreat <= 1)
            return 0;
    }
    int nValue = nReturned + (nResist + 2 * (nDamage + ((bState ? 200 : 0) + nSkillThreat)) + nWeakBonus + 5 * (nPointBonus + nReachBonus)) / 22;
    if (nValue == 0)
        nValue = 1;
    return nValue;
}
