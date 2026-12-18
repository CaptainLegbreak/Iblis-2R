// State, life-ratio, damage and path nomenclature follows D2MOO (MIT).
// The x64 damage storage follows the verified Warlock damage helpers.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct DamageAllocator;
struct WarlockNextHitContext;

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;
    int nY;
};

struct D2UnitStrc
{
    unsigned int dwUnitType;
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };
};

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;
};

struct D2SkillsTxt
{
    unsigned char pad0000[0x70];
    unsigned int nTargetFilter;
    unsigned char pad0074[0x10];
    int nRangeCalc;
    unsigned char pad0088[0xfe];
    unsigned short wDamageResultFlags;
    unsigned int dwHitFlags;
    unsigned char pad018c[4];
    int aLifePercentCalc[3];
    int nNextHitDelayCalc;
};

struct WarlockPetSkillArgsStrc
{
    const D2SkillsTxt* pSkillsTxt;
    int nSkillId;
    int nSkillLevel;
    int nMode;
};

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

struct DamageListEntry
{
    int aWords[3];
};

struct DamageList
{
    DamageListEntry* pData;
    unsigned long long nSize;
    long long nCapacity;
    DamageListEntry aInline[16];

    __forceinline DamageList() : pData(aInline), nSize(0), nCapacity(-9223372036854775807LL + 15)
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
    int aFieldsBeforeDamageList[14];
    DamageList damageList;
    int aFieldsBeforeCallback[16];
    DamageCallbackStorage callback;
};

struct WarlockNextHitPayload
{
    D2DamageStrc tDamage;
    int nHitParam;
    int nNextDelay;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage storage");

using WarlockNextHitFn = int (*)(const WarlockNextHitContext*, D2UnitStrc*);

int sub_00000001402F4D20(D2UnitStrc* pUnit); // 0x00000001402F4D20
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer); // 0x00000001402F5020
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel); // 0x00000001403B5160
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, unsigned int nFilter, WarlockNextHitFn pCallback, WarlockNextHitPayload* pPayload, int nFlags, const char* szFile, int nLine); // 0x00000001404327D0
bool sub_0000000140432C40(D2GameStrc* pGame, D2UnitStrc* pUnit, const D2SkillsTxt* pSkillsTxt, int nSkillId, int nSkillLevel); // 0x0000000140432C40
void sub_0000000140437D00(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel); // 0x0000000140437D00
void sub_0000000140438090(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel); // 0x0000000140438090
int sub_000000014051EAD0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet, int nPercent); // 0x000000014051EAD0
int sub_00000001405210F0_ApplyNextHitDamage(const WarlockNextHitContext* pContext, D2UnitStrc* pTarget); // 0x00000001405210F0

static __forceinline int ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (nDivisor == 0)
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
            return static_cast<int>(static_cast<long long>(nMultiplier) * nValue / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

// 0x0000000140521320
void sub_0000000140521320_TriggerPetSkill(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet, const WarlockPetSkillArgsStrc* pArgs)
{
    if (!pPet)
        return;
    if (!pArgs)
        return;

#line 1500 "D2Game\\src\\Skills\\SkillWar.cpp"
    D2_ASSERT(static_cast<unsigned int>(pArgs->nMode) <= 2);
    const int nMaxLife = sub_00000001402F4D20(pPet);
    const int nLife = STATLIST_UnitGetStatValue(pPet, 6, 0);
    const int nPercent = sub_00000001403B5160(pGame->nDataSet, pPet, pArgs->pSkillsTxt->aLifePercentCalc[pArgs->nMode], pArgs->nSkillId, pArgs->nSkillLevel);
    if (nLife <= ApplyRatio(nMaxLife, nPercent, 100) + 1)
        return;

    sub_000000014051EAD0(pGame, pPlayer, pPet, nPercent);
    WarlockNextHitPayload payload{{}, pArgs->nSkillId, 0};
    payload.nNextDelay = sub_00000001403B5160(pGame->nDataSet, pPlayer, pArgs->pSkillsTxt->nNextHitDelayCalc, pArgs->nSkillId, pArgs->nSkillLevel);
    sub_0000000140438090(pPlayer, &payload.tDamage, pArgs->nSkillId, pArgs->nSkillLevel);
    sub_0000000140437D00(pPlayer, &payload.tDamage, pArgs->nSkillId, pArgs->nSkillLevel);
    payload.tDamage.dwHitFlags |= pArgs->pSkillsTxt->dwHitFlags;
    payload.tDamage.wResultFlags = pArgs->pSkillsTxt->wDamageResultFlags | 0x4001;

    int nX;
    switch (static_cast<int>(pPet->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        nX = pPet->pStaticPath->nX;
        break;
    default:
        nX = pPet->pDynamicPath ? PATH_GetXPosition(pPet->pDynamicPath) : 0;
        break;
    }

    int nY;
    switch (pPet->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        nY = pPet->pStaticPath->nY;
        break;
    default:
        nY = pPet->pDynamicPath ? PATH_GetYPosition(pPet->pDynamicPath) : 0;
        break;
    }

    const int nRange = sub_00000001403B5160(pGame->nDataSet, pPet, pArgs->pSkillsTxt->nRangeCalc, pArgs->nSkillId, pArgs->nSkillLevel);
    if (!sub_0000000140432C40(pGame, pPlayer, pArgs->pSkillsTxt, pArgs->nSkillId, pArgs->nSkillLevel))
    {
#line 1532 "D2Game\\src\\Skills\\SkillWar.cpp"
        SKILLS_IterateAuraTargets(pGame, pPlayer, nX, nY, nRange, pArgs->pSkillsTxt->nTargetFilter, sub_00000001405210F0_ApplyNextHitDamage, &payload, 0, __FILE__, __LINE__);
    }
}
