// Strikes the unit's target with the used skill, starts its lasting effect (0x1404681D0) and sets the elemental length for the
// skill's element. Written from the disassembly.

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2DynamicPathStrc;
struct GamePrefix;
struct D2SkillListStrc;
struct D2SkillStrc;
struct D2SkillsTxt;
struct D2UnitStrc;

struct Damage_1403B5C20;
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

struct Damage_1403B5C20
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    char unk0x08[0x10];
    int nTickCount;
    int dwEnDmgPct;
    char unk0x20[0x8];
    int nDamage28;
    char unk0x2C[0x10];
    int nDamage3C;
    DamageList damageList;                  // 0x40
    int nLength118;
    int nLength11C;
    char unk0x120[0xC];
    int nLength12C;
    char unk0x130[0x14];
    int nEffectParam;
    bool bEffectEnabled;
    unsigned char nConvType;
    char unk0x14A[0x2];
    int dwConvPct;
    char unk0x150[0x8];
    DamageCallbackStorage callback;         // 0x158
};

struct GamePrefix
{
    char unk0x00[0x106];
    unsigned char version;                 // 0x106
};

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
    char unk0x02[0x27];
    unsigned char nFlags29;                 // 0x29
    char unk0x2A[0x15C];
    unsigned short wResultFlags;            // 0x186
    unsigned int dwHitFlags;                // 0x188
    int nEffectParam;                       // 0x18C
    unsigned int dwCalc[4];                 // 0x190
    char unk0x1A0[0xAD];
    unsigned char nHitClass;                // 0x24D
    char unk0x24E[0x36];
    unsigned char nEType;                   // 0x284
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
};

struct D2SkillListStrc
{
    char unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                // 0x00
    char unk0x04[0x34];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char unk0x40[0xC0];
    D2SkillListStrc* pHolder;               // 0x100
    char unk0x108[0x24];
    int dwOwnerGUID;                            // 0x12C
    char unk0x130[0x8D];
    unsigned char tableIndex;         // 0x1BD
};

struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};

const D2SkillsTxt* sub_000000014006CD90(unsigned char version, int nSkill);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
void sub_0000000140378760(GamePrefix* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
// iblis: differs the same object under the type this unit uses
unsigned short SUNITDMG_GetResultFlags(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014039BD10
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140292CD0
int sub_00000001402C1610(unsigned char version, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
// iblis: differs the same object under the type this unit uses
void sub_00000001403B5C20(D2UnitStrc* pUnit, Damage_1403B5C20* pDamage, int nSkillId, int nSkillLevel);   // 0x00000001403B5C20
// iblis: differs the same object under the type this unit uses
void sub_000000014039BF90(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, Damage_1403B5C20* pDamage, unsigned char nSrcDam);   // 0x000000014039BF90
// iblis: differs the same object under the type this unit uses

int sub_0000000140293A70(unsigned char version, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140293A70
void sub_00000001404681D0(GamePrefix* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nLength, int nSkillId, int nSkillLevel, int dwOwnerGUID);   // 0x00000001404681D0
// iblis: differs the same object under the type this unit uses
void Drain(GamePrefix* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014039B150

inline void SKILLS_SetElementalLength(D2UnitStrc* pUnit, Damage_1403B5C20* pDamage, int nSkillId, int nLength)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pUnit->tableIndex, nSkillId);
    if (!pSkillsTxtRecord)
        return;

    switch (pSkillsTxtRecord->nEType)
    {
    case 4:
        pDamage->nLength118 = nLength;
        break;
    case 5:
        pDamage->nDamage3C = nLength;
        break;
    case 9:
        pDamage->nLength12C = nLength;
        break;
    case 11:
        pDamage->nDamage28 = nLength;
        break;
    case 12:
        pDamage->nLength11C = nLength;
        break;
    }
}

inline D2SkillStrc* SKILLS_GetUsedSkillFromSkillList(D2SkillListStrc* pList)
{
    return pList ? pList->pUsedSkill : nullptr;
}

inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return SKILLS_GetUsedSkillFromSkillList(pUnit->pHolder);
}

inline D2UnitStrc* SUNIT_GetTargetUnit(GamePrefix* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}

// 0x00000001403B6F70
int sub_00000001403B6F70_ElementalHit(GamePrefix* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->version, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill || pSkill->pSkillsTxt->nSkillId != nSkillId)
    {
        return 0;
    }

    Damage_1403B5C20 damage = {};
    damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel), (pSkillsTxtRecord->nFlags29 & 1) != 0, 0);
    if (damage.wResultFlags & 1)
    {
        const int nLength = sub_0000000140293A70(pGame->version, pUnit, nSkillId, nSkillLevel);
        sub_00000001404681D0(pGame, pUnit, pTarget, nLength, nSkillId, nSkillLevel, pUnit->dwOwnerGUID);
        if (pSkillsTxtRecord->nEffectParam)
        {
            damage.nEffectParam = pSkillsTxtRecord->nEffectParam;
        }

        damage.dwEnDmgPct = sub_00000001402C1610(pGame->version, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
        sub_00000001403B5C20(pUnit, &damage, nSkillId, nSkillLevel);
        SKILLS_SetElementalLength(pUnit, &damage, nSkillId, nLength);
    }

    sub_000000014039BF90(pGame, pUnit, pTarget, &damage, 0x80);
    Drain(pGame, pUnit, pTarget, 0, true);
    return 1;
}
// attempt 2
