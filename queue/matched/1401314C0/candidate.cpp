#include "D2Assert.h"

// MISSILE_RollPierce (D2Client/UNIT/Missile.cpp), after 93847's 0x1401BCED0 with this build's inlined stat getters and seed.

struct D2UnitStrc;
struct D2SkillStrc;
struct StatList;
struct StatRecord;

struct Record_1400DD730
{
    char _unk0x00[0x24];
    unsigned char nMissileFlags[4];         // 0x24
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x88 - 0x08];
    StatList* stats;                        // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC

D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250EA0(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
void* Weapon(void* pObject);   // 0x00000001402826C0
int D2Common_11024(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2SkillStrc* pSkill, int nType, int* pHasThrowBonus);   // 0x0000000140294340

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
    {
        return 0;
    }
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }
    return sub_0000000140250F10(pStatList, (nStatId << 16) + nLayer, pRecord);
}

inline int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
    {
        return 0;
    }
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }
    return sub_0000000140250EA0(pStatList, (nStatId << 16) + nLayer, pRecord);
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 6;
    }
    return pUnit->dwUnitType;
}

inline void SEED_InitLowSeed(
D2SeedStrc* pSeed, int nSeed)
{
    pSeed->nHighSeed = 666;
    pSeed->nLowSeed = nSeed;
}


inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed);
inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}
union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};
__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = tSeed.nHighSeed;
    pSeed->nLowSeed = tSeed.nLowSeed;
    return pSeed->nLowSeed;
}

// 0x00000001401314C0
void sub_00000001401314C0(D2UnitStrc* pMissile, D2UnitStrc* pOwner)
{
    int bContinue = 1;
    int nPierce = 0;
    if (pOwner && UNITS_GetUnitType(pOwner) != 0 && UNITS_GetUnitType(pOwner) != 1)
    {
        return;
    }

    unsigned char nDataSet;
    if (!pMissile)
    {
        nDataSet = 0;
    }
    else
    {
        nDataSet = pMissile->nDataSet;
    }
    const int nClassId = (pMissile && pMissile->dwUnitType == 3) ? pMissile->dwClassId : 0;
    if (!(sub_00000001400DD730(nDataSet, nClassId)->nMissileFlags[0] & 4))
    {
        return;
    }

    D2_ASSERT(pOwner);

    int nChance = STATLIST_UnitGetStatValue(pOwner, 166, 0) + STATLIST_UnitGetStatValue(pOwner, 156, 0);
    if (pOwner->dwUnitType == 0)
    {
        D2UnitStrc* pItem = static_cast<D2UnitStrc*>(Weapon(pOwner));
        nChance += D2Common_11024(pOwner, pItem, 0, 3, nullptr);
    }

    if (!nChance)
    {
        return;
    }

    D2SeedStrc tSeed;
    if (pOwner->dwUnitType == 0 && sub_0000000140073B10(g_PlayerIndex) != pOwner)
    {
        nChance = 100;
        SEED_InitLowSeed(&tSeed, 0);
    }
    else
    {
        SEED_InitLowSeed(&tSeed, STATLIST_GetUnitBaseStat(pOwner, 328, 0));
    }

    do
    {
        if (nPierce >= 4)
        {
            break;
        }

        if (SEED_RollLimitedRandomNumber(&tSeed, 100) < nChance)
        {
            ++nPierce;
        }
        else
        {
            bContinue = 0;
        }
    }
    while (bContinue);

    STATLIST_SetUnitStat(pMissile, 328, nPierce, 0);
}
