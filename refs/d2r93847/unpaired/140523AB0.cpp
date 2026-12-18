#include "D2Assert.h"

// State-removal event nomenclature follows D2MOO (MIT).
// The damage storage and destruction follow the verified 0x14051ED00 layout.
struct D2UnitStrc;
struct D2StatListStrc;
struct D2DamageStrc;
struct DamageCallbackStorage;
struct DamageAllocator;

struct D2GameStrc
{
    unsigned char pad0[0x106];
    unsigned char nDataSet;
    unsigned char pad107[0x69];
    int nGameFrame;
};

struct D2SkillsTxt
{
    unsigned char pad0[0x190];
    int nRefreshCalc;
};

struct D2DataTablesStrc
{
    unsigned char pad0[0x11b8];
    unsigned long long nSkillRecords;
    unsigned char pad11c0[0x70];
    unsigned long long nOverlayRecords;
};

void sub_000000014007F5F0(DamageCallbackStorage* pStorage); // 0x000000014007F5F0
DamageAllocator* FOG_GetAllocator(); // 0x00000001412063C0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    unsigned __int64 nTaggedObject;
    char aInlineData[0x20];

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
            sub_000000014007F5F0(this);
        }
    }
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

struct DamageList
{
    void* pData;
    unsigned __int64 nSize;
    __int64 nCapacity;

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
    char aDamage[0x40];
    DamageList damageList;
    char aOtherFields[0x100];
    DamageCallbackStorage callback;
};

struct WarlockStateIds
{
    const int* pIds;
    unsigned long long nCount;
    __forceinline const int* begin() const { return pIds; }
    __forceinline const int* end() const { return pIds + nCount; }
};

struct WarlockStateHitPayload
{
    D2DamageStrc tDamage;
    int nOverlay;
    WarlockStateIds tStates;
};

struct WarlockStateHitContext
{
    D2GameStrc* pGame;
    D2UnitStrc* pAttacker;
    void* pReserved;
    const WarlockStateHitPayload* pPayload;
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId); // 0x0000000140097790
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pTarget, int nState); // 0x00000001402F5940
int STATLIST_GetStatValue(unsigned char nDataSet, D2StatListStrc* pList, int nStat, unsigned short nLayer); // 0x00000001402F5DF0
void STATLIST_SetExpireFrame(D2StatListStrc* pList, int nExpire); // 0x00000001402F7AB0
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet);   // 0x0000000140300A90
int STATES_CheckState(D2UnitStrc* pTarget, int nState); // 0x00000001403351B0
void UNITS_SetOverlay(D2UnitStrc* pTarget, int nOverlay, int nArg); // 0x0000000140349020
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel); // 0x00000001403B5160
void sub_00000001404494B0(D2DamageStrc* pDestination, const D2DamageStrc* pSource); // 0x00000001404494B0
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pTarget, D2DamageStrc* pDamage); // 0x000000014044A9B0
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pTarget, int nArg, D2DamageStrc* pDamage); // 0x000000014044CE80
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pTarget, int nEvent, int nFrame, int nArg5, int nArg6, int nArg7); // 0x000000014048B720

template <class T, class U>
static __forceinline T NarrowCount(U nValue)
{
    const T nNarrowValue = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nNarrowValue) == nValue && nNarrowValue >= 0);
    return nNarrowValue;
}

// 0x0000000140523AB0
int sub_0000000140523AB0(const WarlockStateHitContext* pContext, D2UnitStrc* pTarget)
{
    if (!pTarget)
        return 0;

    const WarlockStateHitPayload* const pPayload = pContext->pPayload;
    bool bHasState = false;
    for (const int& nState : pPayload->tStates)
    {
        if (!STATES_CheckState(pTarget, nState))
            continue;

        bHasState = true;
        D2StatListStrc* const pStatList = STATLIST_GetStatListFromUnitAndState(pTarget, nState);
        if (!pStatList)
            continue;

        const int nSkillId = STATLIST_GetStatValue(pContext->pGame->nDataSet, pStatList, 0x15e, 0);
        const int nSkillLevel = STATLIST_GetStatValue(pContext->pGame->nDataSet, pStatList, 0x15f, 0);
        if (nSkillId <= 0 || nSkillId >= NarrowCount<int>(DATATBLS_GetDataTables(pContext->pGame->nDataSet)->nSkillRecords))
            continue;

        const D2SkillsTxt* const pSkill = SKILLS_GetSkillsTxtRecord(pContext->pGame->nDataSet, nSkillId);
        if (!pSkill)
            continue;

        const int nDuration = sub_00000001403B5160(pContext->pGame->nDataSet, pContext->pAttacker, pSkill->nRefreshCalc, nSkillId, nSkillLevel);
        const int nExpireFrame = pContext->pGame->nGameFrame + nDuration;
        STATLIST_SetExpireFrame(pStatList, nExpireFrame);
        EVENT_SetEvent(pContext->pGame, pTarget, 12, nExpireFrame, 0, 0, 0);
    }

    if (bHasState)
    {
        D2DamageStrc tDamage;
        sub_00000001404494B0(&tDamage, &pPayload->tDamage);
        SUNITDMG_ExecuteEvents(pContext->pGame, pContext->pAttacker, pTarget, 1, &tDamage);
        SUNITDMG_ExecuteMissileDamage(pContext->pGame, pContext->pAttacker, pTarget, &tDamage);

        if (pPayload->nOverlay > 0 &&
            pPayload->nOverlay <= NarrowCount<int>(DATATBLS_GetDataTables(pContext->pGame->nDataSet)->nOverlayRecords))
            UNITS_SetOverlay(pTarget, pPayload->nOverlay, 0);
    }

    return 1;
}
