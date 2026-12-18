// 0x0000000140565520  Source/D2Game/Skills/SkilPal.cpp
// Adapted from Iblis-Codex SKILLS_SrvSt35_Vengeance (1.14d 0x005CFE10, Source/D2Game/SKILLS/SkilPal.cpp), with the
// damage record of the verified 0x140564930 (Smite): a melee hit that adds the skill's fire, cold and lightning
// percentages of a weapon damage roll (each raised by its mastery stat 329/331/330), the cold length, and a hit
// class cycling through 0x20/0x30/0x40 with the used skill's first parameter. D2R asserts the used skill, returns 1
// without a target, and inlines the weapon damage roll and DATATBLS_ApplyRatio.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2InventoryStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
};

struct D2SkillsTxt
{
    char _unk0x00[0x29];
    unsigned char nFlags29;                          // +0x29
    char _unk0x2A[0x15C];
    unsigned short wResultFlags;                     // +0x186
    unsigned int dwHitFlags;                         // +0x188
    char _unk0x18C[0x4];
    unsigned int dwCalc[4];                          // +0x190
    char _unk0x1A0[0xAD];
    unsigned char nHitClass;                         // +0x24D
};

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator(); // 0x00000001412063C0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];
        unsigned long long nTaggedObject;
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackObject* GetObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            if (nTaggedObject & 1)
            {
                DamageAllocator* const pAllocator = FOG_GetAllocator();
                const auto pfFree = pAllocator->pVTable->pfFree;
                auto* const pAllocation = GetObject();
                pfFree(pAllocator, pAllocation);
            }
            nTaggedObject = 1;
        }
    }
};

struct DamageListEntry { int words[3]; };

struct DamageList
{
    DamageListEntry* pData;
    unsigned long long nSize;
    long long nCapacity;
    DamageListEntry aInline[16];

    __forceinline DamageList()
        : pData(aInline), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;                         // +0x00
    unsigned short wResultFlags;                     // +0x04
    unsigned short wExtra;                           // +0x06
    int _unk0x08[4];
    int nTickCount;                                  // +0x18  (dwPhysDamage in Iblis-Codex; the verified tree's name)
    int dwEnDmgPct;                                  // +0x1C
    int dwFireDamage;                                // +0x20
    int dwBurnDamage;                                // +0x24
    int dwBurnLen;                                   // +0x28
    int dwLtngDamage;                                // +0x2C
    int dwMagDamage;                                 // +0x30
    int dwColdDamage;                                // +0x34
    int dwPoisDamage;                                // +0x38
    int dwPoisLen;                                   // +0x3C
    DamageList damageList;                           // +0x40
    int dwColdLen;                                   // +0x118
    int _unk0x11C[10];
    int nEffectParam;                                // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
    bool bEffectEnabled;                             // +0x148
    unsigned char nConvType;                         // +0x149
    char _unk0x14A[0x2];
    int dwConvPct;                                   // +0x14C
    int _unk0x150[2];
    DamageCallbackStorage callback;                  // +0x158
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140339040
unsigned short SUNITDMG_GetResultFlags(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014044B720
int sub_000000014044D710(D2UnitStrc* pUnit, int nArg2, int nArg3, int nMinDamage, int nMaxDamage, int nDamagePercent, int nArg7, unsigned char nSrcDam);   // 0x000000014044D710
D2UnitStrc* sub_00000001404242B0(D2UnitStrc* pUnit);   // 0x00000001404242B0
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
int sub_0000000140388910(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, int nArg3);   // 0x0000000140388910
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
int sub_0000000140337DA0(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nType);   // 0x0000000140337DA0
void SUNITDMG_AllocCombat(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x000000014044B600

static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (nDivisor)
    {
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
    return 0;
}

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned int nLowSeed = pSeed->nLowSeed;
    const unsigned int nHighSeed = pSeed->nHighSeed;
    const unsigned long long lSeed = 0x6AC690C5ull * nLowSeed + nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

static __forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (!(nMax > 0))
        return 0;
    if ((nMax - 1) & nMax)
    {
        return SEED_RollRandomNumber(pSeed) % nMax;
    }
    else
    {
        return SEED_RollRandomNumber(pSeed) & (nMax - 1);
    }
    
    return 0;
}

static __forceinline int SKILLS_RollWeaponPhysicalDamage(D2UnitStrc* pUnit)
{
    int nMinDamage;
    int nMaxDamage;
    if (sub_00000001404242B0(pUnit))
    {
        int nMinStat;
        int nMaxStat;
#line 1210 "D2Game\\src\\Skills\\SkilPal.cpp"
        if (sub_0000000140388910(pUnit, UNITS_GetInventory(pUnit, __FILE__, __LINE__), 0) == 2)
        {
            nMaxStat = 24;
            nMinStat = 23;
        }
        else
        {
            nMaxStat = 22;
            nMinStat = 21;
        }

        nMinDamage = STATLIST_UnitGetStatValue(pUnit, nMinStat, 0);
        nMaxDamage = STATLIST_UnitGetStatValue(pUnit, nMaxStat, 0);
    }
    else
    {
        nMinDamage = STATLIST_UnitGetStatValue(pUnit, 21, 0);
        if (nMinDamage <= 0)
        {
            nMinDamage = 1;
        }

        nMaxDamage = STATLIST_UnitGetStatValue(pUnit, 22, 0);
        if (nMaxDamage <= 1)
        {
            nMaxDamage = 2;
        }
    }

    nMaxDamage <<= 8;
    nMinDamage <<= 8;
    if (nMinDamage < 1)
    {
        nMinDamage = 256;
    }

    if (nMaxDamage <= nMinDamage)
    {
        nMaxDamage = nMinDamage + 256;
    }

    return nMinDamage + SEED_RollLimitedRandomNumber(UNITS_GetSeed(pUnit), nMaxDamage - nMinDamage);
}

// 0x0000000140565520
int SKILLS_SrvSt35_Vengeance(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
#line 1265 "D2Game\\src\\Skills\\SkilPal.cpp"
    D2_ASSERT(pSkill);
    if (!pSkill)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 1;
    }

    D2DamageStrc damage = {};
    damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel), (pSkillsTxtRecord->nFlags29 & static_cast<unsigned char>(gdwBitMasks[0])) != 0, 0);
    if (damage.wResultFlags & 1)
    {
        damage.nTickCount = sub_000000014044D710(pUnit, 1, 0, 0, 0, 0, 0, pSkillsTxtRecord->nHitClass);
        damage.dwHitFlags = 1;
        damage.wResultFlags |= pSkillsTxtRecord->wResultFlags;
        damage.dwHitFlags = pSkillsTxtRecord->dwHitFlags | 1;

        const int nDamage = SKILLS_RollWeaponPhysicalDamage(pUnit);

        int nPercent = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
        if (nPercent)
        {
            const int nMastery = STATLIST_UnitGetStatValue(pUnit, 329, 0);
            if (nMastery)
            {
                nPercent += DATATBLS_ApplyRatio(nPercent, nMastery, 100);
            }
        }
        damage.dwFireDamage += DATATBLS_ApplyRatio(nDamage, nPercent, 100);

        nPercent = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
        if (nPercent)
        {
            const int nMastery = STATLIST_UnitGetStatValue(pUnit, 331, 0);
            if (nMastery)
            {
                nPercent += DATATBLS_ApplyRatio(nPercent, nMastery, 100);
            }
        }
        damage.dwColdDamage += DATATBLS_ApplyRatio(nDamage, nPercent, 100);

        nPercent = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[2], nSkillId, nSkillLevel);
        if (nPercent)
        {
            const int nMastery = STATLIST_UnitGetStatValue(pUnit, 330, 0);
            if (nMastery)
            {
                nPercent += DATATBLS_ApplyRatio(nPercent, nMastery, 100);
            }
        }
        damage.dwLtngDamage += DATATBLS_ApplyRatio(nDamage, nPercent, 100);

        damage.dwColdLen += sub_0000000140337DA0(pGame->nDataSet, pUnit, nSkillId, nSkillLevel, 1);

        const int nParameter = pSkill->nParam1;
        switch (nParameter)
        {
        case 0:
            damage.nEffectParam = 32;
            break;
        case 1:
            damage.nEffectParam = 48;
            break;
        case 2:
            damage.nEffectParam = 64;
            break;
        }
        pSkill->nParam1 = (nParameter + 1) % 3;
    }

    SUNITDMG_AllocCombat(pGame, pUnit, pTarget, &damage, 0x80);
    return 1;
}
