// iblis: std:c++17
#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct Record_1401B7560
{
    char unk0x00[0x190];
    int nCalc0x190;                         // 0x190
};
struct D2DataTablesStrc
{
    char unk0x0000[0x11F0];
    int nRecords_11F0;                       // 0x11F0
    char unk0x11F4[0x74];
    int nRecords_1268;                      // 0x1268
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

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

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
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

    __forceinline DamageCallbackStorage(const DamageCallbackStorage& tOther) : aInlineData{}
    {
        nTaggedObject = 1;
        sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&tOther);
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
    int nAmount;                       // 0x134
    int unk0x138[3];                        // 0x138
    int nEffectParam;                          // 0x144
    bool bHitClassActiveSet;                    // 0x148
    char unk0x149[7];
    int nOverlay;                           // 0x150
    char unk0x154[4];
    DamageCallbackStorage callback;         // 0x158
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

// The states that the strike sets off, and the damage that comes with them.
struct D2StateBurstStrc
{
    D2DamageStrc tDamage;                   // 0x000
    int nOverlay;                           // 0x180
    int unk0x184;                           // 0x184
    int* pStates;                           // 0x188
    unsigned long long nStates;             // 0x190
};
struct D2AuraCallbackStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    char unk0x10[0x8];
    D2StateBurstStrc* pArgs;                // 0x18
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    int nState;                             // 0x20
    float fDelay;                           // 0x24
};

struct Object_1402019A0;
struct Unit_140254A60;
struct Entry_140254A60;
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nState);   // 0x000000014029D380
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nState);   // 0x0000000140254A60
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage);   // 0x0000000140398940
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014039A0C0
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300
// iblis: differs its third parameter is unused, and the callers in this build leave r8 unset
struct StatList;
struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0

inline int STATLIST_GetBaseStatValue(unsigned char nVersion, StatList* pStatList, int nStat, unsigned short nLayer)
{
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return BaseStat(pStatList, nStat << 16 | nLayer, pRecord);
}

// Starts every listed state on the target afresh, for as long as its skill gives it, and lands the damage once if there was any.
// 0x0000000140457FF0
int sub_0000000140457FF0(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pTarget)
{
    if (!pTarget)
        return 0;
    D2StateBurstStrc* pArgs = pAuraCallback->pArgs;
    bool bAny = false;
    const int* const pEnd = pArgs->pStates + pArgs->nStates;
    for (const int* pState = pArgs->pStates; pState != pEnd; ++pState)
    {
        if (!sub_000000014029D380(pTarget, *pState))
            continue;
        bAny = true;
        D2StatListStrc* pStatList = reinterpret_cast<D2StatListStrc*>(sub_0000000140254A60(reinterpret_cast<Unit_140254A60*>(pTarget), *pState));
        if (!pStatList)
            continue;
        const int nSkillId = STATLIST_GetBaseStatValue(pAuraCallback->pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStatList), 350, 0);
        const int nSkillLevel = STATLIST_GetBaseStatValue(pAuraCallback->pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStatList), 351, 0);
        if (nSkillId <= 0 || nSkillId >= DATATBLS_GetDataTables(pAuraCallback->pGame->nItemsTxtVersion)->nRecords_11F0)
            continue;
        Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pAuraCallback->pGame->nItemsTxtVersion, nSkillId);
        if (!pSkillsTxt)
            continue;
        const int nLength = sub_00000001402C1610(pAuraCallback->pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pAuraCallback->pOwner), pSkillsTxt->nCalc0x190, nSkillId, nSkillLevel);
        const int nExpireFrame = pAuraCallback->pGame->dwGameFrame + nLength;
        if (nExpireFrame > 0)
            pStatList->dwFlags |= 2;
        pStatList->fDelay = static_cast<float>(nExpireFrame);
        Event(pAuraCallback->pGame, pTarget, 12, nExpireFrame, nullptr, 0, 0, 0);
    }
    if (bAny)
    {
        D2DamageStrc tDamage(pArgs->tDamage);
        SUNITDMG_ExecuteEvents(pAuraCallback->pGame, pAuraCallback->pOwner, pTarget, 1, &tDamage);
        SUNITDMG_ExecuteMissileDamage(pAuraCallback->pGame, pAuraCallback->pOwner, pTarget, &tDamage);
        const int nOverlay = pArgs->nOverlay;
        if (nOverlay > 0 && nOverlay <= DATATBLS_GetDataTables(pAuraCallback->pGame->nItemsTxtVersion)->nRecords_1268)
            UNITS_SetOverlay(pTarget, nOverlay);
    }
    return 1;
}
