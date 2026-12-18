// Adapted from Iblis-Codex MISSMODE_SrvHit47_MoltenBoulder (1.14d, Source/D2Game/MISSILES/MissMode.cpp) and D2MOO
// iblis: std:c++17
// (MIT): the boulder damages everything in its range under the missile's cast id (only large monsters stop it) and
// leaves its fire sub-missiles behind.
#include "D2Assert.h"

struct D2DynamicPathStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2MissilesTxt
{
    char _unk0x00[0x46];
    short wHitSubMissile[1];                         // +0x46
    char _unk0x48[0x28];
    int dwHitPar[3];                                 // +0x70
    char _unk0x7C[0x54];
    unsigned int dwHitFlags;                         // +0xD0
    unsigned short wResultFlags;                     // +0xD4
};

struct D2SkillsTxt
{
    char _unk0x00[0x84];
    unsigned int dwAuraRangeCalc;                    // +0x84
};

// An optional 24-byte value (three scalars, not a buffer: it sits below the damage record on the frame); only its
// "has a value" byte is written here.
struct D2OptionalAreaStrc
{
    D2OptionalAreaStrc() : bHasValue(false) {}

    void* pBegin;                                    // +0x00
    void* pEnd;                                      // +0x08
    void* pCapacity;                                 // +0x10
    bool bHasValue;                                  // +0x18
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
    int _unk0x08[4];
    int nTickCount;                                  // +0x18  (dwPhysDamage in Iblis-Codex; the verified tree's name)
    int dwEnDmgPct;                                  // +0x1C
    int _unk0x20[3];
    int dwLtngDamage;                                // +0x2C
    int _unk0x30[4];
    DamageList damageList;
    int _unk0x118[11];
    int nEffectParam;                                // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
    bool bEffectEnabled;                             // +0x148
    unsigned char nConvType;                         // +0x149
    char _unk0x14A[0x2];
    int dwConvPct;                                   // +0x14C
    int _unk0x150[2];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nMissileId);   // 0x0000000140166040
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void sub_0000000140465420(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage);   // 0x0000000140465420
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
void sub_0000000143E2B652_Unknown(D2UnitStrc* pUnit, int nCastId);
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int sub_0000000140098540(unsigned char nDataSet, int nMonsterId, int nFlag);   // 0x0000000140098540
void sub_0000000140467420(D2GameStrc* pGame, D2UnitStrc* pMissile, int nSubMissile, int nRange, int nParam);   // 0x0000000140467420
int sub_0000000140437820(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, D2DamageStrc* pDamage, int nArg7, const D2OptionalAreaStrc& tArea);   // 0x0000000140437820
// iblis: differs this caller tests the result: nonzero when something was hit
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x0000000140460F10
int MISSMODE_SrvHit47_MoltenBoulder(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
#line 5519 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 1;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
    {
        return 1;
    }

#line 5537 "D2Game\\src\\Missiles\\MissMode.cpp"
    if (pUnit && (UNITS_GetUnitType(pUnit) != 1 || !sub_0000000140098540(pGame->nDataSet, UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__), 11)))
    {
        return 2;
    }

    const int nX = UNITS_GetClientX(pMissile);
    const int nY = UNITS_GetClientY(pMissile);

    int nResult = 1;

    D2DamageStrc damage = {};
    sub_0000000140465420(pGame, pOwner, pMissile, pUnit, &damage);

    int nRange = pMissilesTxtRecord->dwHitPar[0];
    if (nRange <= 0)
    {
        const int nSkillId = sub_00000001403BC450(pMissile);
        const int nLevel = sub_00000001403BB470(pMissile);
        const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
        if (!pSkillsTxtRecord)
        {
            return 1;
        }

        nRange = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nLevel);
        if (nRange < 1)
        {
            nRange = 1;
        }
    }

    damage.dwHitFlags |= pMissilesTxtRecord->dwHitFlags;
    damage.wResultFlags |= pMissilesTxtRecord->wResultFlags;

    const int nPreviousCastId = GetUnitCastId(pOwner);
    sub_0000000143E2B652_Unknown(pOwner, GetUnitCastId(pMissile));
    if (!sub_0000000140437820(pGame, pOwner, nX, nY, nRange, &damage, 0, D2OptionalAreaStrc()))
    {
        nResult = 3;
    }
    sub_0000000143E2B652_Unknown(pOwner, nPreviousCastId);

    int nParam = pMissilesTxtRecord->dwHitPar[1];
    if (nParam < 1)
    {
        nParam = 1;
    }

    sub_0000000140467420(pGame, pMissile, pMissilesTxtRecord->wHitSubMissile[0], nRange, nParam);
    return nResult;
}
