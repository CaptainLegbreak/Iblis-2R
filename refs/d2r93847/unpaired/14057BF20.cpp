// 0x000000014057BF20  Source/D2Game/Skills/SkillMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo107_Mosquito (1.14d, Source/D2Game/SKILLS/SkillMonst.cpp) and D2MOO (MIT): the
// suck-blood strike: physical and elemental damage plus poison, mana and stamina drain rolled between the skill's
// min and max, the attacker healed by dwCalc[2] percent of the physical damage; repeats for the remaining count.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SeedStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    unsigned int dwCalc[4];                          // +0x190
    char _unk0x1A0[0x18];
    int dwParam[1];                                  // +0x1B8
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
    int nParam2;                                     // +0x28
    int nTargetType;                                 // +0x2C
    int nTargetGUID;                                 // +0x30
};

struct DamageCallbackStorage;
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

    void Reset();

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            Reset();
        }
    }
};

// Frees the heap-held callback and marks the storage empty. Inlined into the zero-initialised damage's destructor,
// called out of line for the copied one. The second test reads the first byte (the tag bit) on its own, which keeps
// the original's re-read of the tagged word.
// 0x000000014007F5F0
inline void DamageCallbackStorage::Reset()
{
    if (nTaggedObject & 1)
    {
        DamageAllocator* const pAllocator = FOG_GetAllocator();
        const auto pfFree = pAllocator->pVTable->pfFree;
        void* pAllocation;
        if (aInlineData[0] & 1)
        {
            pAllocation = reinterpret_cast<void*>(nTaggedObject & ~1ull);
        }
        else
        {
            pAllocation = this;
        }
        pfFree(pAllocator, pAllocation);
    }
    nTaggedObject = 1;
}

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

// non-original: the zeroing of the scalar ranges is written through raw arrays, because the copy constructor
// (0x1404494B0) keeps this from being an aggregate that `= {}` would zero.
struct D2DamageStrc
{
    union
    {
        struct
        {
            unsigned int dwHitFlags;                 // +0x00
            unsigned short wResultFlags;             // +0x04
            unsigned short wExtra;                   // +0x06
            int _unk0x08[4];
            int nTickCount;                          // +0x18  (dwPhysDamage in Iblis-Codex; the verified tree's name)
            int dwEnDmgPct;                          // +0x1C
            int dwFireDamage;                        // +0x20
            int _unk0x24;
            int dwBurnLen;                           // +0x28
            int dwLtngDamage;                        // +0x2C
            int _unk0x30[2];
            int dwPoisDamage;                        // +0x38
            int dwPoisLen;                           // +0x3C
        };
        int aHead[0x10] = {};
    };
    DamageList damageList;                           // +0x40
    union
    {
        struct
        {
            int dwColdLen;                           // +0x118
            int dwFrzLen;                            // +0x11C
            int nField0120;                          // +0x120
            int nField0124;                          // +0x124  (dwManaLeech in Iblis-Codex)
            int nField0128;                          // +0x128  (dwStamLeech in Iblis-Codex)
            int nCalculatedEffect;                   // +0x12C
            int _unk0x130[5];
            int nEffectParam;                        // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
            bool bEffectEnabled;                     // +0x148
            unsigned char nConvType;                 // +0x149
            int dwConvPct;                           // +0x14C
            int _unk0x150[2];
        };
        int aTail[0x10] = {};
    };
    DamageCallbackStorage callback;                  // +0x158

    D2DamageStrc() = default;
    D2DamageStrc(const D2DamageStrc& tOther);   // 0x00000001404494B0
    __forceinline ~D2DamageStrc() {}
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
int sub_0000000140348650(D2UnitStrc*, D2UnitStrc*, int, int);   // 0x0000000140348650
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int sub_00000001403385B0(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bDoubled);   // 0x00000001403385B0
int sub_0000000140338160(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bDoubled);   // 0x0000000140338160
void sub_0000000140438090(D2UnitStrc*, D2DamageStrc*, int, int);   // 0x0000000140438090
void sub_0000000140437D00(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140437D00
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
int sub_0000000140337DA0(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bUnk);   // 0x0000000140337DA0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x00000001402F4D20
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage);   // 0x000000014044CE80
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014044A9B0
void sub_000000014034D990(D2UnitStrc* pUnit, int nParam);   // 0x000000014034D990
int UNITS_GetFrameCount(const D2UnitStrc* pUnit);   // 0x00000001403494C0
void UNITS_SetFrameCount(D2UnitStrc* pUnit, int nFrames);   // 0x000000014034D8C0

static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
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

// 0x000000014057BF20
int SKILLS_SrvDo107_Mosquito(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SUNIT_GetServerUnit(pGame, pSkill->nTargetType, pSkill->nTargetGUID);
    if (!pTarget)
    {
        return 0;
    }

    if (!sub_0000000140348650(pUnit, pTarget, 0, 0))
    {
        return 0;
    }

    int nCount = pSkill->nParam1;
    D2DamageStrc damage;
    D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);
    if (!pSeed)
    {
        return 0;
    }

    const int nMin = sub_00000001403385B0(pGame->nDataSet, pUnit, nSkillId, nSkillLevel, 1) >> 8;
    const int nMax = sub_0000000140338160(pGame->nDataSet, pUnit, nSkillId, nSkillLevel, 1) >> 8;
    sub_0000000140438090(pUnit, &damage, nSkillId, nSkillLevel);
    sub_0000000140437D00(pUnit, &damage, nSkillId, nSkillLevel);
    damage.dwPoisDamage = 2 * (SEED_RollLimitedRandomNumber(pSeed, nMax - nMin) + nMin);
    damage.dwPoisLen = sub_0000000140337DA0(pGame->nDataSet, pUnit, nSkillId, nSkillLevel, 1);
    const int nMinShifted = nMin << 8;
    damage.nField0124 = (SEED_RollLimitedRandomNumber(pSeed, nMax - nMin) << 8) + nMinShifted;
    damage.nField0128 = (SEED_RollLimitedRandomNumber(pSeed, nMax - nMin) << 8) + nMinShifted;
    damage.wResultFlags = 1;

    const int nPercent = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[2], nSkillId, nSkillLevel);
    const int nHeal = DATATBLS_ApplyRatio(damage.nTickCount, nPercent, 100);
    const int nLife = STATLIST_UnitGetStatValue(pUnit, 6, 0) + nHeal;
    const int nMaxLife = STATLIST_GetMaxLifeFromUnit(pUnit);
    STATLIST_SetUnitStat(pUnit, 6, nLife < nMaxLife ? nLife : nMaxLife, 0);
    SUNITDMG_ExecuteEvents(pGame, pUnit, pTarget, 1, &damage);
    if (!STATLIST_UnitGetStatValue(pTarget, 6, 0))
    {
        damage.wResultFlags |= 2;
    }

    SUNITDMG_ExecuteMissileDamage(pGame, pUnit, pTarget, &damage);
    --nCount;
    if (nCount > 0)
    {
        pSkill->nParam1 = nCount;
        sub_000000014034D990(pUnit, pSkillsTxtRecord->dwParam[0]);
        UNITS_SetFrameCount(pUnit, UNITS_GetFrameCount(pUnit) + 1);
    }

    return 1;
}
