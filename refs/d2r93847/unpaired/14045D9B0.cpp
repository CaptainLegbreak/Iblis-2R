// 0x000000014045D9B0  Source/D2Game/Missiles/MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvHit13_GlacialSpike_HellMeteorDown (1.14d, Source/D2Game/MISSILES/MissMode.cpp)
// and D2MOO (MIT): area damage of dwHitPar[0] (or the skill's aura range) around the missile, with the elemental
// length from dwHitPar[1] (or the aura length); D2R deals it under the missile's cast id.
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
    char _unk0x00[0x70];
    int dwHitPar[3];                                 // +0x70
    char _unk0x7C[0x54];
    unsigned int dwHitFlags;                         // +0xD0
    unsigned short wResultFlags;                     // +0xD4
};

struct D2SkillsTxt
{
    char _unk0x00[0x80];
    unsigned int dwAuraLenCalc;                      // +0x80
    unsigned int dwAuraRangeCalc;                    // +0x84
};

struct D2OptionalAreaStrc
{
    D2OptionalAreaStrc() : bHasValue(false) {}

    void* pBegin;                                    // +0x00
    void* pEnd;                                      // +0x08
    void* pCapacity;                                 // +0x10
    bool bHasValue;                                  // +0x18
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
            int _unk0x30[3];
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
            int nField0124;                          // +0x124
            int _unk0x128;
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

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
void sub_0000000143E2B652_Unknown(D2UnitStrc* pUnit, int nCastId);
unsigned char MISSILE_GetRecordField10C(int nDataSet, int nMissileId);   // 0x00000001403BB060
int sub_0000000140437820(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nDamage, D2DamageStrc* pDamage, int nArg7, const D2OptionalAreaStrc& tArea);   // 0x0000000140437820
// iblis: differs this caller tests the result (eax) to return 3 when nothing was hit, so it returns int
void sub_0000000140465D60(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage);   // 0x0000000140465D60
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

inline void MISSMODE_SetElementalLength(D2GameStrc* pGame, D2UnitStrc* pMissile, D2DamageStrc* pDamage, int nLength)
{
#line 768 "D2Game\\src\\Missiles\\MissMode.cpp"
    switch (MISSILE_GetRecordField10C(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__)))
    {
    case 4:
        pDamage->dwColdLen = nLength;
        break;
    case 5:
        pDamage->dwPoisLen = nLength;
        break;
    case 9:
        pDamage->nCalculatedEffect = nLength;
        break;
    case 11:
        pDamage->dwBurnLen = nLength;
        break;
    case 12:
        pDamage->dwFrzLen = nLength;
        break;
    }
}

// 0x000000014045D9B0
int MISSMODE_SrvHit13_GlacialSpike_HellMeteorDown(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
#line 3979 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 1;
    }

    const int nSkillId = sub_00000001403BC450(pMissile);
    const int nLevel = sub_00000001403BB470(pMissile);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 1;
    }

    int nRange = pMissilesTxtRecord->dwHitPar[0];
    if (nRange <= 0)
    {
        const unsigned int nCalc = pSkillsTxtRecord->dwAuraRangeCalc;
        D2UnitStrc* pCaster = SUNIT_GetOwner(pGame, pMissile);
        nRange = sub_00000001403B5160(pGame->nDataSet, pCaster, nCalc, nSkillId, nLevel);
        if (nRange < 1)
        {
            nRange = 1;
        }
    }

    int nLength = pMissilesTxtRecord->dwHitPar[1];
    if (nLength <= 0)
    {
        const unsigned int nCalc = pSkillsTxtRecord->dwAuraLenCalc;
        D2UnitStrc* pCaster = SUNIT_GetOwner(pGame, pMissile);
        nLength = sub_00000001403B5160(pGame->nDataSet, pCaster, nCalc, nSkillId, nLevel);
    }

    const int nX = UNITS_GetClientX(pMissile);
    const int nY = UNITS_GetClientY(pMissile);

    D2DamageStrc damage;
    sub_0000000140465D60(pGame, pMissile, pUnit, &damage);
    if (nLength > 0)
    {
        MISSMODE_SetElementalLength(pGame, pMissile, &damage, nLength);
    }

    damage.dwHitFlags |= pMissilesTxtRecord->dwHitFlags;
    damage.wResultFlags |= pMissilesTxtRecord->wResultFlags;

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    int nPreviousCastId = 0;
    if (pOwner)
    {
        nPreviousCastId = GetUnitCastId(pOwner);
        sub_0000000143E2B652_Unknown(pOwner, GetUnitCastId(pMissile));
    }

    if (!sub_0000000140437820(pGame, pOwner, nX, nY, nRange, &damage, 0, D2OptionalAreaStrc()))
    {
        if (pOwner)
        {
            sub_0000000143E2B652_Unknown(pOwner, nPreviousCastId);
        }
        return 3;
    }

    if (pOwner)
    {
        sub_0000000143E2B652_Unknown(pOwner, nPreviousCastId);
    }
    return 1;
}
