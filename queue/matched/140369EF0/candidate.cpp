// Rolls a skill's elemental damage for a unit and puts it, with its length, into the damage record. Returns the damage.
#include "D2Assert.h"
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct Unit
{
    char unk0x000[0x28];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x030[0x18D];
    unsigned char tableIndex;                // 0x1BD
};
struct Record_1401B7560
{
    char unk0x000[0x284];
    unsigned char nElement;                 // 0x284
};
struct Damage_140369EF0
{
    char unk0x00[0x08];
    int nSkill;                             // 0x08
    unsigned char b0C;                      // 0x0C
};
struct Object_1401B5340;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
int sub_000000014024C5B0(unsigned char nVersion, Unit* pUnit, int nSkill, int nLevel, int n5);   // 0x000000014024C5B0
int SKILLS_GetMaxElemDamage(unsigned char nVersion, Unit* pUnit, int nSkill, int nLevel, int n5);   // 0x000000014024C840
int sub_000000014024CAB0(unsigned char nVersion, Object_1401B5340* pUnit, int nSkill, int nLevel);   // 0x000000014024CAB0
void sub_0000000140364990(Unit* pUnit, Damage_140369EF0* pDamage, int nElement, int nDamage, int nLength, void* p6, void* p7);   // 0x0000000140364990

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
inline D2SeedStrc* GetSeed(Unit* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline unsigned char GetVersion(Unit* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

// 0x0000000140369EF0
int sub_0000000140369EF0(Unit* pUnit, Damage_140369EF0* pDamage, int nSkill, int nLevel)
{
    const unsigned char nVersion = GetVersion(pUnit);
    Record_1401B7560* pRecord = sub_0000000140067390(nVersion, nSkill);
    if (!pRecord)
        return 0;
    pDamage->nSkill = nSkill;
    pDamage->b0C = 1;
    const int nLength = sub_000000014024CAB0(nVersion, (Object_1401B5340*)pUnit, nSkill, nLevel);
    const int nMin = sub_000000014024C5B0(nVersion, pUnit, nSkill, nLevel, 1);
    const int nMax = SKILLS_GetMaxElemDamage(nVersion, pUnit, nSkill, nLevel, 1);
    const int nDamage = SEED_RollLimitedRandomNumber(GetSeed(pUnit), nMax - nMin) + nMin;
    sub_0000000140364990(pUnit, pDamage, pRecord->nElement, nDamage, nLength, nullptr, nullptr);
    return nDamage;
}
