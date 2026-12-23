#include "D2Assert.h"

struct StatList;
struct StatRecord;
struct D2GameStrc;
union D2SeedStrc
{
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
    unsigned long long lSeed;
};
inline unsigned long long SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return lSeed;
}
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    char unk0x10[0x18];
    D2SeedStrc tSeed;                       // 0x28
    char unk0x30[0x58];
    StatList* stats;                        // 0x88
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Record_14006CAE0
{
    char unk0x00[0x40];
    unsigned int bNoPreventHeal : 1;        // 0x40
    char unk0x44[0xC];
    short nMonType;                         // 0x50
};
struct D2StatStrc
{
    unsigned short nLayer;                  // 0x00
    unsigned short nStat;                   // 0x02
    int nValue;                             // 0x04
};
struct D2CurseStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    D2UnitStrc* pTarget;                    // 0x08
    int nSkill;                             // 0x10
    int nSkillLevel;                        // 0x14
    int nDuration;                          // 0x18
    int nStat;                              // 0x1C
    int nStatValue;                         // 0x20
    int nState;                             // 0x24
    void (*pStateRemoveCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, int nState);   // 0x28
};
struct D2SkillStrc;
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);   // 0x0000000140250F10
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
int sub_0000000140254600(D2UnitStrc*, int, unsigned short);   // 0x0000000140254600
int sub_0000000140256420(D2StatListStrc* pStatList, int nStatId, D2StatStrc* pBuffer, int nBufferSize);   // 0x0000000140256420
int UNITS_GetDefense(D2UnitStrc* pUnit);   // 0x0000000140281B40
int sub_0000000140281FE0(D2UnitStrc* pUnit);   // 0x0000000140281FE0
void* Weapon(void*);   // 0x00000001402826C0
int SKILLS_GetWeaponMasteryBonus(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2SkillStrc* pSkill, int nType);   // 0x00000001402945D0
unsigned int sub_0000000140392D30(unsigned char nVersion, int nFirst, int nSecond);   // 0x0000000140392D30
void SUNITDMG_ApplyTargetDefenseModifiers(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int* pAttackRate, int* pDefense);   // 0x000000014039B4C0
StatList* ApplyState(D2CurseStrc* pCurse);   // 0x00000001403AEF40

inline int STATLIST_UnitGetStatValue(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(stats, (nStat << 16) + nLayer, pRecord);
}
inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}
inline int D2_MIN(int a, int b) { return a < b ? a : b; }
inline int D2_MAX(int a, int b) { return a > b ? a : b; }
inline int STATLIST_CopyStats(D2UnitStrc* pUnit, int nStat, D2StatStrc* pBuffer, int nBufferSize)
{
    D2StatListStrc* pStatList = reinterpret_cast<D2StatListStrc*>(pUnit->stats);
    if (!pStatList || pStatList->dwFlags >= 0)
        return 0;
    return sub_0000000140256420(pStatList, nStat, pBuffer, nBufferSize);
}
inline Record_14006CAE0* DATATBLS_GetMonStats(const D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return nullptr;
    return sub_000000014006CAE0(pUnit->nItemsTxtVersion, pUnit->dwClassId);
}
inline void SUNITDMG_PreventMonsterHeal(D2UnitStrc* pAttacker, D2UnitStrc* pDefender)
{
    if (pAttacker->dwUnitType != 0 || pDefender->dwUnitType != 1)
        return;
    if (!sub_0000000140254600(pAttacker, 117, 0))
        return;
    const Record_14006CAE0* pMonStats = sub_000000014006CAE0(pAttacker->nItemsTxtVersion, pDefender->dwClassId);
    if (pMonStats && pMonStats->bNoPreventHeal)
        return;
    D2CurseStrc tCurse;
    tCurse.pUnit = pAttacker;
    tCurse.pTarget = pDefender;
    tCurse.nSkill = 0;
    tCurse.nSkillLevel = 1;
    tCurse.nDuration = 120000;
    tCurse.nStat = 31;
    tCurse.nStatValue = 0;
    tCurse.nState = 52;
    tCurse.pStateRemoveCallback = nullptr;
    ApplyState(&tCurse);
}

// Rolls whether an attack hits: attack rate against defense, weighted by the levels, never under 5 or over 95 percent.
// 0x000000014039B7E0
int SUNITDMG_IsHitSuccessful(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, int bMissile)
{
    if (!pDefender || !pAttacker)
        return 0;
    const int nDefenderLevel = STATLIST_UnitGetStatValue(pDefender, 12, 0);
    int nTotalDefense = UNITS_GetDefense(pDefender);
    if (bMissile)
        nTotalDefense += STATLIST_UnitGetStatValue(pDefender, 32, 0);
    else
        nTotalDefense += STATLIST_UnitGetStatValue(pDefender, 33, 0);
    const int nAttackerLevel = STATLIST_UnitGetStatValue(pAttacker, 12, 0);
    int nAttackRate;
    int nToHitPercent = 0;
    if (pAttacker->dwUnitType == 0)
    {
        nAttackRate = sub_0000000140281FE0(pAttacker);
        SUNITDMG_ApplyTargetDefenseModifiers(pAttacker, pDefender, &nAttackRate, &nTotalDefense);
        if (!bMissile)
        {
            D2UnitStrc* pWeapon = static_cast<D2UnitStrc*>(Weapon(pAttacker));
            if (pWeapon)
                nToHitPercent = SKILLS_GetWeaponMasteryBonus(pAttacker, pWeapon, nullptr, 0);
        }
        nToHitPercent += nStatValue + sub_0000000140254600(pAttacker, 119, 0);
        const Record_14006CAE0* pMonStats = DATATBLS_GetMonStats(pDefender);
        if (pMonStats && pMonStats->nMonType > 0)
        {
            const int nMonType = pMonStats->nMonType;
            D2StatStrc aStats[128];
            const int nStats = STATLIST_CopyStats(pAttacker, 179, aStats, 128);
            for (int i = 0; i < nStats; ++i)
            {
                if (sub_0000000140392D30(pAttacker->nItemsTxtVersion, aStats[i].nLayer, nMonType))
                    nToHitPercent += aStats[i].nValue;
            }
        }
    }
    else
    {
        nAttackRate = STATLIST_UnitGetStatValue(pAttacker, 19, 0);
        nAttackRate += nStatValue + 5 * STATLIST_UnitGetStatValue(pAttacker, 2, 0);
        nToHitPercent = STATLIST_UnitGetStatValue(pAttacker, 119, 0);
    }
    nAttackRate += DATATBLS_ApplyRatio(nAttackRate, nToHitPercent, 100);
    if (nTotalDefense < 0)
    {
        nAttackRate -= nTotalDefense;
        nTotalDefense = 0;
    }
    if (nAttackRate < 0)
    {
        nTotalDefense -= nAttackRate;
        nAttackRate = 0;
    }
    if (nTotalDefense < 0)
        nTotalDefense = 0;
    int nToHitFactor = 100;
    if (nAttackRate + nTotalDefense)
        nToHitFactor = 100 * nAttackRate / (nAttackRate + nTotalDefense);
    int nChanceToHit = 2 * nAttackerLevel * nToHitFactor / (nDefenderLevel + nAttackerLevel);
    nChanceToHit = D2_MIN(D2_MAX(nChanceToHit, 5), 95);
    if (static_cast<int>(static_cast<unsigned int>(SEED_Roll(&pAttacker->tSeed)) % 100) < nChanceToHit)
    {
        SUNITDMG_PreventMonsterHeal(pAttacker, pDefender);
        return 1;
    }
    return 0;
}
