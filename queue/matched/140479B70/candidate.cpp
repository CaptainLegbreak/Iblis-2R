// Source/D2Game/Skills/SkillMonst.cpp
// Server skill do function 100 (Iblis-Codex SKILLS_SrvDo100_DiabCold, 1.14d; D2MOO, MIT): Diablo's cold touch: a
// hit that always lands, freezes for the skill's elemental length and shows the skill's overlay on the target.

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2DataTables;
struct D2DataTablesSlotStrc;
struct D2DynamicPathStrc;
struct D2GameStrc;
struct Record_1400F94C0;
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
    char unk0x08[0x10];
    int nTickCount;
    char unk0x1C[0x24];
    DamageList damageList;                  // 0x40
    char unk0x118[0x4];
    int dwFrzLen;
    char unk0x120[0x24];
    int nEffectParam;
    char unk0x148[0x10];
    DamageCallbackStorage callback;         // 0x158
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;                 // 0x106
};

struct D2SkillsTxt
{
    char unk0x00[0x6E];
    short wSrvOverlay;                      // 0x6E
    char unk0x70[0x116];
    unsigned short wResultFlags;            // 0x186
    unsigned int dwHitFlags;                // 0x188
    int nEffectParam;                       // 0x18C
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    char unk0x04[0x34];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char unk0x40[0x48];
    StatList* stats;          // 0x88
    char unk0x90[0x94];
    unsigned int dwFlagEx;                   // 0x124
    char unk0x128[0x95];
    unsigned char tableIndex;                 // 0x1BD
};

struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2DataTables
{
    char unk0x00[0x1268];
    unsigned long long nOverlayTxtRecordCount; // 0x1268
};

struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    char unk0x08[0x8];
};

const D2SkillsTxt* sub_000000014006CD90(unsigned char nItemsTxtVersion, int nSkill);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
int sub_0000000140293A70(unsigned char nItemsTxtVersion, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140293A70
struct Unit;
struct Damage_1403B5C20;
int RollElements(Unit* pUnit, Damage_1403B5C20* pDamage, int nSkill, int nLevel);   // 0x00000001403B5C20
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage);   // 0x0000000140398940
Record_1400F94C0* sub_00000001400F94C0(unsigned char nDataFlag, int nStatId);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nLayer_StatId, Record_1400F94C0* pItemStatCostTxtRecord);   // 0x0000000140250F10
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014039A0C0
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300
// iblis: differs its third parameter is unused, and the callers in this build leave r8 unset
// iblis: differs the same object under the type this unit uses

inline void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet)
{
    if (pUnit)
    {
        unsigned int dwFlagEx = pUnit->dwFlagEx;
        if (bSet)
           pUnit->dwFlagEx = dwFlagEx | 0x40;
        else
           pUnit->dwFlagEx = dwFlagEx & ~0x40u;
    }
}

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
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

inline int DATATBLS_GetOverlayTxtCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return static_cast<int>(g_aDataTables[nVersion].pDataTables->nOverlayTxtRecordCount);
}

// 0x0000000140479B70
int SKILLS_SrvDo100_DiabCold(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 1;
    }

    D2DamageStrc damage = {};
    damage.wResultFlags |= 1;
    damage.wResultFlags |= pSkillsTxtRecord->wResultFlags;
    damage.dwHitFlags |= pSkillsTxtRecord->dwHitFlags;
    if (pSkillsTxtRecord->nEffectParam)
    {
        damage.nEffectParam = pSkillsTxtRecord->nEffectParam;
    }

    damage.dwFrzLen = sub_0000000140293A70(pGame->nItemsTxtVersion, pUnit, nSkillId, nSkillLevel);
    RollElements((Unit*)pUnit, (Damage_1403B5C20*)&damage, nSkillId, nSkillLevel);
    SUNITDMG_ExecuteEvents(pGame, pUnit, pTarget, 1, &damage);
    if (!STATLIST_UnitGetStatValue(pTarget, 6, 0))
    {
        damage.wResultFlags |= 2;
    }

    SUNITDMG_ExecuteMissileDamage(pGame, pUnit, pTarget, &damage);
    if (pSkillsTxtRecord->wSrvOverlay > 0 && pSkillsTxtRecord->wSrvOverlay <= DATATBLS_GetOverlayTxtCount(pGame->nItemsTxtVersion))
    {
        UNITS_SetOverlay(pTarget, pSkillsTxtRecord->wSrvOverlay);
    }

    return 1;
}
