// iblis: std:c++17
#include "D2Assert.h"
#include <emmintrin.h>

extern "C" float ceilf(float);   // 0x0000000141518C38

struct D2UnitStrc;
struct D2SeedStrc { unsigned int nLowSeed, nHighSeed; };
struct D2GameStrc
{
    char pad00[0x106];
    unsigned char nVersion;                 // 0x106
};
struct D2MissileDataStrc
{
    char pad00[0xC];
    short nSkillId, nSkillLevel;            // 0x0C
    char pad10[0x20];
    unsigned int dwFlags;                   // 0x30
};
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned int dwUnitId;
    int nMode;
    D2MissileDataStrc* pMissileData;        // 0x10
    char pad18[0x10];
    D2SeedStrc tSeed;                       // 0x28
    char pad30[0xB8];
    int nOwnerType, nOwnerId;               // 0xE8
    char padF0[0x38];
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
};
struct Record_1400C5F30
{
    char pad00[0xB4];
    unsigned int dwCritChanceCalc;               // 0xB4
};

struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};
struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0*);   // 0x000000014005EF70
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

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

    __forceinline DamageCallbackStorage(const DamageCallbackStorage& tOther)
    {
        nTaggedObject = 1;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(aInlineData + 0x08), _mm_set_epi64x(0, 0));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(aInlineData + 0x18), _mm_set_epi32(0, 0, 0, 0));
        sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<DamageCallbackStorage*>(&tOther)));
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
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct DamageListEntry { int words[3]; };

struct DamageAllocationRef { void* pMemory; };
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
            const DamageAllocationRef tAllocation = { pData };
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, tAllocation.pMemory);
        }
    }
};

struct D2DamageHeadStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int aFieldsBeforeList[14];
};
struct D2DamageTailStrc
{
    int aFieldsBeforeAmount[7];
    int nAmount;
    int aOtherFields[3];
    int nEffectParam;
    bool bHitClassActiveSet;
    int aLaterFields[3];
};
struct D2DamageStrc : D2DamageHeadStrc
{
    DamageList damageList;
    D2DamageTailStrc tTail;
    DamageCallbackStorage callback;
    __forceinline D2DamageStrc() : D2DamageHeadStrc{}, tTail{} {}
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80
inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

inline unsigned int MISSILE_GetFlags(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->dwFlags;
}

D2DamageStrc* sub_000000014034DEE0(D2DamageStrc* pDamage, D2DamageStrc* pSource);   // 0x000000014034DEE0
int MISSILE_EvaluateMissileFormula(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nLevel);   // 0x000000014028D750

inline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkillLevel;
}
inline unsigned int* MISSILE_GetFlagsPtr(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3 || !pUnit->pMissileData)
        return nullptr;
    return &pUnit->pMissileData->dwFlags;
}
inline bool MISSILE_CheckFlag(D2UnitStrc* pUnit, unsigned int dwFlag)
{
    const unsigned int* pFlags = MISSILE_GetFlagsPtr(pUnit);
    return pFlags && (*pFlags & dwFlag);
}

inline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

// 0x00000001403A89E0
void sub_00000001403A89E0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget, D2DamageStrc* pDamage)
{
    {
        D2DamageStrc tEmpty;
        sub_000000014034DEE0(pDamage, &tEmpty);
    }
    pDamage->wResultFlags |= 0x20;
    if (!MISSILE_CheckFlag(pMissile, 4))
        return;
    const Record_1400C5F30* pRecord = sub_00000001400C5F30(pGame->nVersion, UNITS_GetClassId(pMissile));
    if (!pRecord)
        return;
    const int nLevel = MISSILE_GetLevel(pMissile);
    const int nMissileId = UNITS_GetClassId(pMissile);
    const unsigned int nCalc = pRecord->dwCritChanceCalc;
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    const int nChance = MISSILE_EvaluateMissileFormula(pGame->nVersion, pMissile, pOwner, nCalc, nMissileId, nLevel);
    if (nChance > 0 && static_cast<int>(SEED_Roll(&pMissile->tSeed) % 100) < nChance)
        pDamage->wResultFlags |= 0x40;
}
