// Damage flags and the two hit-processing interfaces follow D2MOO (MIT).
// The inline damage list and erased callback are specific to this build.

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2GameStrc;
struct D2SkillsTxt;
struct D2UnitStrc;

struct D2DamageStrc;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];    // 0x00
        unsigned long long nTaggedObject;   // 0x00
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
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();                 // 0x00
    void (*pfFree)(DamageAllocator*, void*); // 0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;   // 0x00
};

struct DamageListEntry { int aWords[3]; };

struct DamageList
{
    DamageListEntry* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0xC0];                     // 0x18

    __forceinline DamageList() : pData(reinterpret_cast<DamageListEntry*>(aInline)), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int aFieldsBeforeTickCount[4];
    int nTickCount;
    char unk0x1C[0x24];
    DamageList damageList;                  // 0x40
    int aFieldsBeforeCalculatedEffect[5];
    int nCalculatedEffect;
    char unk0x130[0x28];
    DamageCallbackStorage callback;         // 0x158
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;                 // 0x106
};

struct D2SkillsTxt
{
    char unk0x00[0x190];
    int dwCalc;                             // 0x190
};

struct D2UnitStrc
{
    char unk0x00[0x124];
    unsigned int dwFlagEx;                // 0x124
    char unk0x128[0x4];
    int dwOwnerGUID;                            // 0x12C
};

const D2SkillsTxt* sub_000000014006CD90(unsigned char nItemsTxtVersion, int nSkillId);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
int sub_00000001402C1610(unsigned char, D2UnitStrc*, int, int, int);   // 0x00000001402C1610
void SUNITDMG_ExecuteEvents(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, D2DamageStrc*);   // 0x0000000140398940
void SUNITDMG_ExecuteMissileDamage(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, D2DamageStrc*);   // 0x000000014039A0C0

inline unsigned int Helper_34F5A0(D2UnitStrc* pObject)
{
    D2_ASSERT(pObject);
    if (!pObject)
        return 0;
    return (pObject->dwFlagEx >> 2) & 1;
}

inline int GetUnitCastId(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->dwOwnerGUID;
}

inline void SetUnitCastId(D2UnitStrc* pUnit, int dwOwnerGUID)
{
    D2_ASSERT(pUnit);
    pUnit->dwOwnerGUID = dwOwnerGUID;
}

// 0x0000000140453E70
int sub_0000000140453E70(D2GameStrc* pGame, D2UnitStrc*, D2UnitStrc* pAttacker,
    D2UnitStrc* pDefender, int, int nSkillId, int nSkillLevel, int dwOwnerGUID)
{
    if (!pAttacker || !pDefender || !Helper_34F5A0(pDefender))
        return 0;

    const int nId = nSkillId;
    const D2SkillsTxt* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nId);
    if (!pSkillsTxt)
        return 0;

    D2DamageStrc tDamage{};
    tDamage.wResultFlags = 0x24;
    tDamage.nTickCount = 0;
    tDamage.nCalculatedEffect = sub_00000001402C1610(pGame->nItemsTxtVersion, pAttacker, pSkillsTxt->dwCalc, nId, nSkillLevel);

    int nOldCastId = GetUnitCastId(pDefender);
    SetUnitCastId(pDefender, dwOwnerGUID);
    SUNITDMG_ExecuteEvents(pGame, pAttacker, pDefender, 1, &tDamage);
    SUNITDMG_ExecuteMissileDamage(pGame, pAttacker, pDefender, &tDamage);
    SetUnitCastId(pDefender, nOldCastId);
    return 1;
}
