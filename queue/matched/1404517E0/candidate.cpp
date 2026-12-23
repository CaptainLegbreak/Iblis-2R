// Damage/storage types and stat terminology follow the verified Warlock hit routines and D2MOO (MIT).

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2GameStrc;
struct Record_1400F94C0;
struct D2MonsterDataStrc;
struct D2SkillsTxt;
struct StatList;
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
    char unk0x08[0x38];
    DamageList damageList;                  // 0x40
    int aFieldsBeforeAmount[7];
    int nAmount;
    char unk0x138[0x20];
    DamageCallbackStorage callback;         // 0x158
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;                // 0x106
};

struct D2SkillsTxt
{
    char unk0x00[0x190];
    int dwCalc1;                            // 0x190
    int dwCalc2;                            // 0x194
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x8];
    unsigned int mode;                // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x70];
    StatList* stats;          // 0x88
    char unk0x90[0x94];
    unsigned int dwFlagEx;                   // 0x124
    char unk0x128[0x95];
    unsigned char tableIndex;                 // 0x1BD
};

struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned short wFlags;               // 0x1A
};

const D2SkillsTxt* sub_000000014006CD90(unsigned char, int);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
int sub_00000001402C1610(unsigned char, D2UnitStrc*, int, int, int);   // 0x00000001402C1610
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc*);   // 0x0000000140256210
Record_1400F94C0* sub_00000001400F94C0(unsigned char nDataFlag, int nStatId);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nLayer_StatId, Record_1400F94C0* pItemStatCostTxtRecord);   // 0x0000000140250F10
void SUNITDMG_ExecuteEvents(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, D2DamageStrc*);   // 0x0000000140398940
void SUNITDMG_ExecuteMissileDamage(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, D2DamageStrc*);   // 0x000000014039A0C0

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit)
    {
        return pUnit->dwUnitType;
    }
    return 6;
}

inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    return pUnit->mode == 0 || pUnit->mode == 12;
}

inline bool Helper_38E870_CheckTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
    {
        D2MonsterDataStrc* pData = pUnit->pMonsterData;
        if (pData && (pData->wFlags & nFlag))
        {
            return true;
        }
    }
    return false;
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    Record_1400F94C0* pItemStatCostTxtRecord = sub_00000001400F94C0(pUnit->tableIndex, nStatId);
    if (!pItemStatCostTxtRecord)
        return 0;
    return GetTotal(stats, (nStatId << 16) + nLayer, pItemStatCostTxtRecord);
}

// 0x00000001404517E0
int sub_00000001404517E0(D2GameStrc* pGame, D2UnitStrc*, D2UnitStrc* pTarget, D2UnitStrc* pSource,
    D2DamageStrc* pDamage, int nSkillId, int nSkillLevel)
{
    if (!pTarget || !pSource)
        return 0;
    if (UNITS_GetUnitType(pSource) != 0 && UNITS_GetUnitType(pSource) != 1)
        return 0;
    if (UNITS_GetUnitType(pTarget) != 1 || UNITS_IsDead(pTarget))
        return 0;

    const D2SkillsTxt* pSkill = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkill)
        return 0;

    const int nCalc = Helper_38E870_CheckTypeFlag(pTarget, 14) ? pSkill->dwCalc2 : pSkill->dwCalc1;
    const float fThreshold = static_cast<float>(sub_00000001402C1610(pGame->nItemsTxtVersion, pSource, nCalc, nSkillId, nSkillLevel)) / 100.0f;
    if (fThreshold <= 1.1920928955078125e-7f)
        return 0;

    const int nMaxLife = STATLIST_GetMaxLifeFromUnit(pTarget) >> 8;
    if (nMaxLife <= 0)
        return 0;
    const int nDamage = pDamage ? pDamage->nAmount : 0;
    const int nRemainingLife = STATLIST_UnitGetStatValue(pTarget, 6, 0) - nDamage;
    const int nCurrentLife = (nRemainingLife >= 256 ? nRemainingLife : 0) >> 8;
    if (fThreshold >= static_cast<float>(nCurrentLife) / static_cast<float>(nMaxLife))
    {
        constexpr unsigned short nResultFlag = 0x400;
        if (pDamage)
        {
            pDamage->wResultFlags |= nResultFlag;
        }
        else
        {
            D2DamageStrc tDamage{};
            tDamage.wResultFlags |= nResultFlag;
            SUNITDMG_ExecuteEvents(pGame, pSource, pTarget, 0, &tDamage);
            SUNITDMG_ExecuteMissileDamage(pGame, pSource, pTarget, &tDamage);
        }
    }
    return 1;
}
