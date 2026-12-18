// 0x0000000140466EA0  D2Game\src\Missiles\MissMode.cpp
// D2R-only missile pulse (MissMode.cpp): every nInterval frames of the missile's life it damages everything within
// nRange of it (0x140437820), with the hit damage of its owner (0x140465420), the missile record's hit and result
// flags, its hit class when that has both halves, and the skill's +0x70 as the area's extra argument, under the
// missile's cast id. Then the missile's usual do handler (0x140463100) runs. Bad intervals and ranges assert (2483,
// 2488) and give 2, as a missing record does. Shape after the verified MissMode hits 0x14045C070 / 0x14045C840.
#include "D2Assert.h"

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2UnitStrc;

struct D2MissilesTxt
{
    char _unk0x00[0xD0];
    unsigned int dwHitFlags;                         // +0xD0
    unsigned short wResultFlags;                     // +0xD4
};

struct D2SkillsTxt
{
    char _unk0x00[0x70];
    int n70;                                         // +0x70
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
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int MISSILE_GetFramesElapsed(const D2UnitStrc* pMissile);   // 0x00000001403BB0F0
void sub_0000000140465420(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage);   // 0x0000000140465420
int MISSILE_GetHitClass(D2UnitStrc* pItem);   // 0x00000001403BB260
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
void sub_0000000143E2B652_Unknown(D2UnitStrc* pUnit, int nCastId);
void sub_0000000140437820(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, D2DamageStrc* pDamage, int nArg7, const D2OptionalAreaStrc& tArea);   // 0x0000000140437820
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

// 0x0000000140466EA0
int sub_0000000140466EA0(D2GameStrc* pGame, D2UnitStrc* pMissile, int nInterval, int nRange)
{
    if (nInterval <= 0)
    {
#line 2483 "D2Game\\src\\Missiles\\MissMode.cpp"
        D2_ASSERT(false);
        return 2;
    }

    if (nRange <= 0)
    {
#line 2488 "D2Game\\src\\Missiles\\MissMode.cpp"
        D2_ASSERT(false);
        return 2;
    }

#line 2494 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 2;
    }

    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, sub_00000001403BC450(pMissile));
    if (!pSkillsTxtRecord)
    {
        return 2;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!(MISSILE_GetFramesElapsed(pMissile) % nInterval))
    {
        D2DamageStrc damage;
        sub_0000000140465420(pGame, pOwner, pMissile, nullptr, &damage);
        damage.dwHitFlags |= pMissilesTxtRecord->dwHitFlags;
        damage.wResultFlags |= pMissilesTxtRecord->wResultFlags;

        const int nHitClass = MISSILE_GetHitClass(pMissile);
        if ((nHitClass & 0xF0) && (nHitClass & 0x0F))
        {
            damage.nEffectParam = nHitClass;
            damage.bEffectEnabled = true;
        }

        int nPreviousCastId = 0;
        if (pOwner)
        {
            nPreviousCastId = GetUnitCastId(pOwner);
            sub_0000000143E2B652_Unknown(pOwner, GetUnitCastId(pMissile));
        }

        sub_0000000140437820(pGame, pMissile, 0, 0, nRange, &damage, pSkillsTxtRecord->n70, D2OptionalAreaStrc());
        if (pOwner)
        {
            sub_0000000143E2B652_Unknown(pOwner, nPreviousCastId);
        }
    }

    return sub_0000000140463100(pGame, pMissile);
}
