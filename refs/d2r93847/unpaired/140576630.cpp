// Adapted from Iblis-Codex SKILLS_SrvDo122_Hunger (1.14d, Source/D2Game/SKILLS/SkillDruid.cpp) and D2MOO (MIT), after
// the verified D2R SuckBlood (0x1405877E0): a connecting bite adds dwCalc[0] percent damage and dwCalc[1]/[2] life and
// mana leech. D2R hands the record to the combat and the hit frame whether or not it connected.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x186];
    unsigned short wResultFlags;                     // +0x186
    unsigned int dwHitFlags;                         // +0x188
    int nEffectParam;                                // +0x18C
    int dwCalc[3];                                   // +0x190
    char _unk0x19C[0xB1];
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
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int aFieldsBeforeList0[4];
    int nTickCount;                                  // +0x18
    int aFieldsBeforeList1[9];
    DamageList damageList;
    int aFieldsAfterList0[2];
    int nField0120;                                  // +0x120
    int nField0124;                                  // +0x124
    int aFieldsAfterList1[7];
    int nEffectParam;                                // +0x144
    int aFieldsAfterList2[4];
    DamageCallbackStorage callback;
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
void sub_0000000140437000(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel, D2DamageStrc* pDamage, int nArg);   // 0x0000000140437000
void sub_000000014044C030(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, int nArg5, unsigned char nSrcDam);   // 0x000000014044C030
void sub_0000000140437D00(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140437D00
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
void sub_000000014044B2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014044B2B0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void SUNITDMG_AllocCombat(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2DamageStrc* pDamage, unsigned char nFlags);   // 0x000000014044B600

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

// 0x0000000140576630
int SKILLS_SrvDo122_Hunger(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 1;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    D2DamageStrc damage{};
    sub_0000000140437000(pGame, pUnit, pTarget, pSkillsTxtRecord, nSkillId, nSkillLevel, &damage, 0);
    if (damage.wResultFlags & 1)
    {
        damage.dwHitFlags |= 2;
        damage.dwHitFlags |= pSkillsTxtRecord->dwHitFlags;
        damage.wResultFlags |= pSkillsTxtRecord->wResultFlags;
        if (pSkillsTxtRecord->nEffectParam)
        {
            damage.nEffectParam = pSkillsTxtRecord->nEffectParam;
        }

        sub_000000014044C030(pGame, pUnit, pTarget, &damage, 0, pSkillsTxtRecord->nHitClass);
        sub_0000000140437D00(pUnit, &damage, nSkillId, nSkillLevel);
        const int nPercent = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
        damage.nTickCount += DATATBLS_ApplyRatio(damage.nTickCount, nPercent, 100);
        const int nLifeLeech = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
        const int nManaLeech = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[2], nSkillId, nSkillLevel);
        damage.nField0120 += nLifeLeech;
        damage.nField0124 += nManaLeech;
    }

    SUNITDMG_AllocCombat(pGame, pUnit, pTarget, &damage, 0x80);
    sub_000000014044B2B0(pGame, pUnit, pTarget, 0, true);
    return 1;
}
