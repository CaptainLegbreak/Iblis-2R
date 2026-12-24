// Source/D2Game/Skills/SkilPal.cpp
// melee strike for dwCalc[0] percent more damage, with the skill's converted share, elemental damage and result
// and hit flags. D2R asserts the used skill and drops the melee range check.

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2DynamicPathStrc;
struct Game;
struct D2SkillListStrc;
struct D2SkillStrc;
struct D2SkillsTxt;
struct D2UnitStrc;

struct D2DamageStrc;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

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
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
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
            DamageAllocator* const pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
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
    int dwEnDmgPct;
    char unk0x20[0x20];
    DamageList damageList;                  // 0x40
    char unk0x118[0x2C];
    int nEffectParam;
    bool bEffectEnabled;
    unsigned char nConvType;
    char unk0x14A[0x2];
    int dwConvPct;
    char unk0x150[0x8];
    DamageCallbackStorage callback;         // 0x158
};

struct Game
{
    char unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
    char unk0x107[0x69];
    int frame;                         // 0x170
};

struct D2SkillsTxt
{
    char unk0x00[0x29];
    unsigned char nFlags29;                 // 0x29
    char unk0x2A[0x76];
    short wAuraState;                       // 0xA0
    char unk0xA2[0xE4];
    unsigned short wResultFlags;            // 0x186
    unsigned int dwHitFlags;                // 0x188
    int nEffectParam;                       // 0x18C
    unsigned int dwCalc[4];                 // 0x190
    char unk0x1A0[0xAD];
    unsigned char nHitClass;                // 0x24D
    char unk0x24E[0x36];
    unsigned char nEType;                   // 0x284
};

struct D2SkillListStrc
{
    char unk0x00[0x18];
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x4];
    int id;                           // 0x08
    char unk0x0C[0x2C];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char unk0x40[0xC0];
};

struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};

const D2SkillsTxt* sub_0000000140067390(unsigned char nDataSet, int nSkill);   // 0x0000000140067390
// iblis: differs the same object under the type this unit uses
void sub_000000014032D070(Game* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
unsigned short SUNITDMG_GetResultFlags(Game* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x00000001403507F0
// iblis: differs the same object under the type this unit uses
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014024BD10
int sub_000000014028D240(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
// iblis: differs the same object under the type this unit uses
void sub_0000000140369EF0(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140369EF0
// iblis: differs the same object under the type this unit uses
void sub_0000000140350A70(Game* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x0000000140350A70
// iblis: differs the same object under the type this unit uses

struct D2StatListStrc
{
    char unk0x00[0x1C];
    unsigned int dwFlags;                   // 0x1C
    int nState;                             // 0x20
    float fDelay;                     // 0x24
};
struct D2DataTables
{
    char unk0x00[0x298];
    unsigned long long nStatesTxtRecordCount; // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
D2StatListStrc* sub_000000014020EC20(D2UnitStrc* pUnit, int nState);   // 0x000000014020EC20
// iblis: differs the same object under the type this unit uses
D2StatListStrc* FOG_AllocPool(unsigned int dwFlags, unsigned int nExpireFrame, int nUnitType, unsigned int nUnitId);   // 0x000000014020D7D0
struct StatListCallback_140255AD0
{
    char unk0x00[0x80];
    void* pfnOnRemove;                      // 0x80
};
template<class List, class Callback>
inline void STATLIST_SetRemoveCallback(List* pList, Callback pfnRemove)
{
    reinterpret_cast<StatListCallback_140255AD0*>(pList)->pfnOnRemove = reinterpret_cast<void*>(pfnRemove);
}
// iblis: differs the same object under the type this unit uses
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x000000014020DFF0
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001402554A0
// iblis: differs the same object under the type this unit uses
void EVENT_ScheduleTimer(Game* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pfCallback, int nArg5, int nArg6, int nArg7);   // 0x00000001402EC000
void sub_000000014041B5C0(D2UnitStrc* pUnit, D2StatListStrc* pList, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel);   // 0x000000014041B5C0
// iblis: differs the same object under the type this unit uses
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nDataSet, D2UnitStrc* pUnit, int nState, D2StatListStrc* pList);   // 0x0000000140363150
// iblis: differs the same object under the type this unit uses

inline int DATATBLS_GetStatesTxtCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return static_cast<int>(g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount);
}

inline void STATLIST_SetExpireFrame(D2StatListStrc* pList, int nExpireFrame)
{
    if (nExpireFrame > 0)
        pList->dwFlags |= 2;
    pList->fDelay = static_cast<float>(nExpireFrame);
}

inline D2UnitStrc* SUNIT_GetTargetUnit(Game* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}

// 0x0000000140427370
int sub_0000000140427370_HitAndSetState(Game* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_0000000140067390(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (pTarget)
    {
        D2DamageStrc damage = {};
        damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel), (pSkillsTxtRecord->nFlags29 & 1) != 0, 0);
        if (damage.wResultFlags & 1)
        {
            damage.wResultFlags |= pSkillsTxtRecord->wResultFlags;
            damage.dwHitFlags |= pSkillsTxtRecord->dwHitFlags;
            if (pSkillsTxtRecord->nEffectParam)
            {
                damage.nEffectParam = pSkillsTxtRecord->nEffectParam;
            }

            damage.dwEnDmgPct = sub_000000014028D240(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
            if (pSkillsTxtRecord->nEType > 0)
            {
                damage.dwConvPct = sub_000000014028D240(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[3], nSkillId, nSkillLevel);
                if (damage.dwConvPct > 0)
                {
                    damage.nConvType = pSkillsTxtRecord->nEType;
                }
            }

            sub_0000000140369EF0(pUnit, &damage, nSkillId, nSkillLevel);
        }

        unsigned char nSrcDam = pSkillsTxtRecord->nHitClass;
        if (!nSrcDam)
        {
            nSrcDam = 0x80;
        }

        sub_0000000140350A70(pGame, pUnit, pTarget, &damage, nSrcDam);
    }

    if (pSkillsTxtRecord->wAuraState >= 0 && pSkillsTxtRecord->wAuraState < DATATBLS_GetStatesTxtCount(pGame->nDataSet))
    {
        int nExpireFrame = pGame->frame + sub_000000014028D240(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
        if (nExpireFrame <= pGame->frame)
        {
            nExpireFrame = pGame->frame + 10;
        }

        D2StatListStrc* pList = sub_000000014020EC20(pUnit, pSkillsTxtRecord->wAuraState);
        if (!pList)
        {
            pList = FOG_AllocPool(2, nExpireFrame, pUnit->dwUnitType, pUnit->id);
            if (!pList)
            {
                return 1;
            }

            pList->nState = pSkillsTxtRecord->wAuraState;
            STATLIST_SetRemoveCallback(pList, SKILLS_RemoveStateAndRefreshPassives);
            Merge(pUnit, pList, 1);
            sub_00000001402554A0(pUnit, pSkillsTxtRecord->wAuraState, 1);
        }

        STATLIST_SetExpireFrame(pList, nExpireFrame);
        EVENT_ScheduleTimer(pGame, pUnit, 12, nExpireFrame, nullptr, 0, 0, 0);
        sub_000000014041B5C0(pUnit, pList, pSkillsTxtRecord, nSkillId, nSkillLevel);
    }

    return 1;
}
