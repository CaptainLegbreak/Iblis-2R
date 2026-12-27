#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;          // 0x00
    unsigned int nHighSeed;         // 0x04
};
struct D2UnitStrc
{
    char unk0x000[0x28];
    D2SeedStrc tSeed;               // 0x028
    char unk0x030[0x18D];
    unsigned char nVersion;         // 0x1BD
};
struct PhysicalDamage_14036A060
{
    char unk0x00[0x18];
    int nPhysical;                  // 0x18
};
struct Record_1401B7560;

Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
int SKILLS_GetMinPhysDamage(unsigned char nVersion, D2UnitStrc* pUnit, int nSkill, int nLevel, int bShow);   // 0x000000014024BF80
int SKILLS_GetMaxPhysDamage(unsigned char nVersion, D2UnitStrc* pUnit, int nSkill, int nLevel, int bShow);   // 0x000000014024C1C0

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ULL * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}
inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (nMax & (nMax - 1))
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}
inline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->tSeed;
}

// Rolls a skill's physical damage and adds it to the damage record.
// 0x000000014036A060
void D2GAME_RollPhysicalDamage(D2UnitStrc* pUnit, PhysicalDamage_14036A060* pDamage, int nSkill, int nLevel)
{
    const unsigned char nVersion = GetVersion(pUnit);
    if (!sub_0000000140067390(nVersion, nSkill))
        return;
    const int nMin = SKILLS_GetMinPhysDamage(nVersion, pUnit, nSkill, nLevel, 0);
    const int nMax = SKILLS_GetMaxPhysDamage(nVersion, pUnit, nSkill, nLevel, 0);
    const int nDamage = SEED_RollLimitedRandomNumber(UNITS_GetSeed(pUnit), nMax - nMin) + nMin;
    pDamage->nPhysical += nDamage;
}
