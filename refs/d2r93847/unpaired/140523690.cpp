#include "D2Assert.h"

// Damage storage follows the verified 0x140520A00 layout. Classic skill
// fields, damage flags, and area iteration signatures follow D2MOO (MIT).
struct D2GameStrc;
struct D2UnitStrc;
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
        unsigned __int64 nTaggedObject;
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackObject* getObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (DamageCallbackObject* pObject = getObject())
        {
            pObject->~DamageCallbackObject();
            if (nTaggedObject & 1)
            {
                DamageAllocator* const pAllocator = FOG_GetAllocator();
                const auto pfFree = pAllocator->pVTable->pfFree;
                pfFree(pAllocator, getObject());
            }
            nTaggedObject = 1;
        }
    }
};

struct DamageListEntry
{
    unsigned int nData[3];
};

struct DamageList
{
    void* pData;
    unsigned __int64 nSize;
    __int64 nCapacity;
    DamageListEntry aInline[16];

    __forceinline DamageList()
        : pData(aInline), nSize(0), nCapacity(static_cast<__int64>((1ull << 63) | 16))
    {
    }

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
    int nField0008;
    int nField000c;
    int nField0010;
    int nField0014;
    int nField0018;
    int nField001c;
    int nField0020;
    int nField0024;
    int nField0028;
    int nField002c;
    int nField0030;
    int nField0034;
    int nField0038;
    int nField003c;
    DamageList damageList;
    int nField0118;
    int nField011c;
    int nField0120;
    int nField0124;
    int nField0128;
    int nField012c;
    int nField0130;
    int nAmount;
    int nField0138;
    int nField013c;
    int nField0140;
    int nEffectParam;
    bool bEffectEnabled;
    unsigned char nField0149;
    unsigned short nField014a;
    unsigned int nField014c;
    unsigned __int64 nField0150;
    DamageCallbackStorage callback;
};


struct D2GameStrc
{
    unsigned char pad0[0x106];
    unsigned char nDataSet;
};

struct D2SkillsTxt
{
    unsigned char pad0[0x6e];
    short wAuraOverlay;
    unsigned int dwAuraFilter;
    unsigned char pad1[0x10];
    int dwAuraRangeCalc;
    unsigned char pad2[0x1a];
    short wAuraTargetState;
    unsigned char pad3[0xe2];
    unsigned short wResultFlags;
    unsigned int dwHitFlags;
    unsigned char pad4[4];
    int nDamageCalc1;
    int nDamageCalc2;
};

struct D2StatesTxt
{
    unsigned char pad0[0x1e];
    unsigned short wGroup;
};

struct D2DataTables
{
    unsigned char pad0[0x298];
    unsigned long long nStates;
};

struct StateIdList
{
    int* pData;
    unsigned long long nSize;
    long long nCapacity;
    int aInline[4];

    __forceinline StateIdList()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = static_cast<long long>((1ull << 63) | 4);
    }

    __forceinline ~StateIdList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
            pData = nullptr;
        }
    }
};

struct WarlockStateHitPayload
{
    D2DamageStrc tDamage;
    int nOverlay = -1;
    StateIdList tStates;
};

struct WarlockStateHitContext;
using AuraCallback = int (*)(const WarlockStateHitContext*, D2UnitStrc*);

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char, int);  // 0x0000000140097790
int sub_00000001402141A0(unsigned char);  // 0x00000001402141A0
const D2StatesTxt* sub_000000014021B0C0(unsigned char, int);  // 0x000000014021B0C0
const D2DataTables* DATATBLS_GetDataTables(unsigned char);  // 0x0000000140300A90
int sub_000000014034FB00(D2UnitStrc*, unsigned int);  // 0x000000014034FB00
int sub_00000001403B5160(unsigned char, D2UnitStrc*, int, int, int);  // 0x00000001403B5160
void SKILLS_IterateAuraTargets(D2GameStrc*, D2UnitStrc*, int, int, int, unsigned int, AuraCallback, const WarlockStateHitPayload*, int, const char*, int);  // 0x00000001404327D0
bool sub_0000000140432C40(D2GameStrc*, D2UnitStrc*, const D2SkillsTxt*, int, int);  // 0x0000000140432C40
void sub_0000000140437D00(D2UnitStrc*, D2DamageStrc*, int, int);  // 0x0000000140437D00
void sub_0000000140438090(D2UnitStrc*, D2DamageStrc*, int, int);  // 0x0000000140438090
void sub_000000014051D630(StateIdList*, const int&);  // 0x000000014051D630
int sub_0000000140523AB0(const WarlockStateHitContext*, D2UnitStrc*);  // 0x0000000140523AB0

template <class T, class U>
static __forceinline T NarrowCount(U nValue)
{
    const T nNarrowValue = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nNarrowValue) == nValue && nNarrowValue >= 0);
    return nNarrowValue;
}

// 0x0000000140523690
int sub_0000000140523690_ApplyGroupedStateDamage(D2GameStrc* pGame, D2UnitStrc* pCaster, int nSkillId, int nSkillLevel)
{
    if (!sub_000000014034FB00(pCaster, 0x20000000))
        return 1;

    const D2SkillsTxt* pSkill = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkill)
        return 0;

    const D2StatesTxt* pState = sub_000000014021B0C0(pGame->nDataSet, pSkill->wAuraTargetState);
    if (pSkill->wAuraTargetState < 0 || pSkill->wAuraTargetState >= sub_00000001402141A0(pGame->nDataSet))
        return 0;

    WarlockStateHitPayload payload{};
    sub_0000000140438090(pCaster, &payload.tDamage, nSkillId, nSkillLevel);
    sub_0000000140437D00(pCaster, &payload.tDamage, nSkillId, nSkillLevel);
    payload.tDamage.nField0120 += sub_00000001403B5160(pGame->nDataSet, pCaster, pSkill->nDamageCalc1, nSkillId, nSkillLevel);
    payload.tDamage.nField0124 += sub_00000001403B5160(pGame->nDataSet, pCaster, pSkill->nDamageCalc2, nSkillId, nSkillLevel);
    payload.tDamage.wResultFlags |= pSkill->wResultFlags | 1;
    payload.tDamage.dwHitFlags |= pSkill->dwHitFlags | 0x20;

    if (pState->wGroup != 0)
    {
        for (int i = 0; i < NarrowCount<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStates); ++i)
        {
            const D2StatesTxt* pCandidate = sub_000000014021B0C0(pGame->nDataSet, i);
            if (pCandidate && pCandidate->wGroup && pState->wGroup == pCandidate->wGroup)
            {
                const int nStateId = i;
                sub_000000014051D630(&payload.tStates, nStateId);
            }
        }
    }
    else
    {
        sub_000000014051D630(&payload.tStates, static_cast<int>(pSkill->wAuraTargetState));
    }

    payload.nOverlay = pSkill->wAuraOverlay;
    if (!sub_0000000140432C40(pGame, pCaster, pSkill, nSkillId, nSkillLevel))
    {
        const int nRange = sub_00000001403B5160(pGame->nDataSet, pCaster, pSkill->dwAuraRangeCalc, nSkillId, nSkillLevel);
#line 2601 "D2Game\\src\\Skills\\SkillWar.cpp"
        SKILLS_IterateAuraTargets(pGame, pCaster, 0, 0, nRange, pSkill->dwAuraFilter, sub_0000000140523AB0, &payload, 0, __FILE__, __LINE__);
    }
    return 1;
}

