// iblis: std:c++17
// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct GamePrefix;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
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

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140BB4BD0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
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
            sub_000000014005F1C0((Tagged14005F1C0*)this);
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
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    D2DamageStrc(const D2DamageStrc& other);   // 0x00000001403991D0

    unsigned int dwHitFlags;                // 0x000
    unsigned short wResultFlags;            // 0x004
    unsigned short wExtra;                  // 0x006
    int unk0x008[14];                       // 0x008
    DamageList damageList;                  // 0x040
    int unk0x118[7];                        // 0x118
    int nTotalDamage;                       // 0x134
    int unk0x138[3];                        // 0x138
    int nHitClass;                          // 0x144
    bool bFixedHitClass;                    // 0x148
    char unk0x149[0xF];
    DamageCallbackStorage callback;         // 0x158
};

struct D2SkillsTxt
{
    char unk0x00[0x29];
    unsigned char bAlwaysHit : 1;           // 0x29
    char unk0x2A[0x15C];
    unsigned short wResultFlags;            // 0x186
};
struct D2AuraDamageArgsStrc
{
    const D2SkillsTxt* pSkillsTxtRecord;    // 0x00
    const D2DamageStrc* pDamage;            // 0x08
    int nSkillId;                           // 0x10
    int nSkillLevel;                        // 0x14
    int unk0x18;
    unsigned int dwHitFlags;                // 0x1C
    unsigned char nSrcDam;                  // 0x20
};
struct D2AuraCallbackStrc
{
    GamePrefix* pGame;                      // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    void* unk0x10;
    const D2AuraDamageArgsStrc* pArgs;      // 0x18
};
int sub_0000000140282B00(D2UnitStrc* pUnit);   // 0x0000000140282B00
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140292CD0
unsigned short SUNITDMG_GetResultFlags(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014039BD10
void sub_00000001403955A0(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, int nArg5, unsigned char nSrcDam);   // 0x00000001403955A0
// iblis: differs the same object under the type this unit uses
void SUNITDMG_AllocCombat(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x000000014039BF90
// iblis: differs the same object under the type this unit uses
void Drain(GamePrefix* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg4, bool bArg5);   // 0x000000014039B150

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int SKILLS_GetMeleeRangeOffset(D2UnitStrc* pUnit)
{
    const int nUnitType = UNITS_GetUnitType(pUnit);
    return -(sub_0000000140282B00(pUnit) + (nUnitType == 1 ? 3 : 1));
}

inline unsigned short SKILLS_GetResultFlags(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nSkillId, int nSkillLevel, bool bAlwaysHit, int nRangeOffset)
{
    const int nToHit = SKILLS_GetToHitFactor(pAttacker, nSkillId, nSkillLevel);
    return SUNITDMG_GetResultFlags(pGame, pAttacker, pDefender, nToHit, bAlwaysHit, nRangeOffset);
}

// Aura callback: the target in reach takes the skill's damage when the attack hits it.
// 0x0000000140450EF0
int sub_0000000140450EF0(const D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pTarget)
{
    const D2AuraDamageArgsStrc* pArgs = pAuraCallback->pArgs;
    D2DamageStrc tDamage(*pArgs->pDamage);
    const int nRangeOffset = SKILLS_GetMeleeRangeOffset(pAuraCallback->pOwner);
    GamePrefix* pGame = pAuraCallback->pGame;
    const D2SkillsTxt* pSkillsTxtRecord = pArgs->pSkillsTxtRecord;
    if (pSkillsTxtRecord->wResultFlags & 1)
    {
        tDamage.wResultFlags = pSkillsTxtRecord->wResultFlags;
    }
    else
    {
        tDamage.wResultFlags = SKILLS_GetResultFlags(pGame, pAuraCallback->pOwner, pTarget, pArgs->nSkillId, pArgs->nSkillLevel, pSkillsTxtRecord->bAlwaysHit, nRangeOffset);
        if (tDamage.wResultFlags & 1)
            tDamage.wResultFlags |= pSkillsTxtRecord->wResultFlags;
    }
    if (tDamage.wResultFlags & 1)
    {
        tDamage.dwHitFlags |= pArgs->dwHitFlags;
        if (pArgs->nSrcDam)
            sub_00000001403955A0(pAuraCallback->pGame, pAuraCallback->pOwner, pTarget, &tDamage, 0, pArgs->nSrcDam);
        SUNITDMG_AllocCombat(pAuraCallback->pGame, pAuraCallback->pOwner, pTarget, &tDamage, 0x80);
        Drain(pAuraCallback->pGame, pAuraCallback->pOwner, pTarget, nRangeOffset, true);
    }
    return 1;
}
