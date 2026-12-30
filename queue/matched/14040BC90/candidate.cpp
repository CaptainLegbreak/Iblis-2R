#include "D2Assert.h"

struct D2GameStrc
{
    char p00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2SkillsTxt
{
    char p00[0x70];
    int dwAuraFilter;                       // 0x70
    short wAuraStat[6];                     // 0x74
    unsigned int dwAuraLenCalc;             // 0x80
    unsigned int dwAuraRangeCalc;           // 0x84
    unsigned int dwAuraStatCalc[6];         // 0x88
    short wAuraState;                       // 0xA0
    short wAuraTargetState;                 // 0xA2
    short wAuraEvent[4];                    // 0xA4
    short wAuraEventFunc[4];                // 0xAC
    char pB4[6];
    short wPassiveStat[14];                 // 0xBA
    char pD6[2];
    unsigned int dwPassiveCalc[14];         // 0xD8
    char p110[0x80];
    unsigned int dwCalc[4];                 // 0x190
};
struct D2DifficultyLevelsTxt
{
    char p00[0x18];
    int dwAiCurseDivisor;                   // 0x18
    char p1C[0x68];
};
struct D2DataTables
{
    char p00[0x298];
    int nStatesTxtRecordCount;              // 0x2D0
    char p2D4[0xF94];
    int nOverlayTxtRecordCount;             // 0x1268
    char p126C[0x2C];
    int nItemStatCostTxtRecordCount;        // 0x1298
    char p129C[0x27C];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt; // 0x1518
    int nDifficultyLevelsTxtRecordCount;    // 0x1520
};
struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    void* pUnused;                          // 0x08
};
struct D2UnitStrc;
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char p01[0x37];
    UnitEvent* next;                        // 0x38
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct StatList;
struct AiControl_14040FEA0
{
    char p00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerId;                           // 0x68
    int nOwnerType;                         // 0x6C
};
struct MonsterData_14040FEA0
{
    char p00[0x38];
    AiControl_14040FEA0* pAiControl;        // 0x38
    char p40[8];
    int nValue;                             // 0x48
    int nKind;                              // 0x4C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    MonsterData_14040FEA0* pMonsterData;    // 0x010
    char p18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p30[0x58];
    StatList* pStatList;                    // 0x088
    char p90[0x58];
    int nOwnerType;                          // 0x0E8
    int nOwnerId;                            // 0x0EC
    char pF0[0x34];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char p130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char p150[0x6D];
    unsigned char nTableIndex;              // 0x1BD
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
void SUNIT_SetAlignment(D2UnitStrc* pUnit, unsigned char nAlignment, int bSet);   // 0x000000014032E850
// iblis: differs the same object under the type this unit uses
void sub_00000001403EABE0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nType);   // 0x00000001403EABE0
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
// iblis: differs the same object under the type this unit uses

__forceinline D2DataTables* DATATBLS_GetDataTables(const unsigned char& nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
struct D2CurseArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    int bResetAi;                           // 0x10
    int bUpdateAnimRate;                    // 0x14
    int nSkillId;                           // 0x18
    int nSkillLevel;                        // 0x1C
    int nOwnerGuid;                         // 0x20
    int nDuration;                          // 0x24
    int nAuraStat[6];                       // 0x28
    int nAuraStatCalc[6];                   // 0x40
    int nAuraTargetState;                   // 0x58
    int nCalcValue;                         // 0x5C
    short nAuraEvent[4];                    // 0x60
    short nAuraEventFunc[4];                // 0x68
};

struct D2CurseStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    D2UnitStrc* pTarget;                    // 0x08
    int nSkill;                             // 0x10
    int nSkillLevel;                        // 0x14
    int nDuration;                          // 0x18
    int nStat;                              // 0x1C
    int nStatValue;                         // 0x20
    int nState;                             // 0x24
    void (*pStateRemoveCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, int nState);   // 0x28
};
int sub_000000014040F240(void* pUnused, D2UnitStrc* pUnit, int nStat, int nValue);   // 0x000000014040F240
// iblis: differs the same object under the type this unit uses
// noalias: the link had this function's body and knew that it does not keep the record it gets
__declspec(noalias) StatList* ApplyState(D2CurseStrc* pCurse);   // 0x0000000140363230
// iblis: differs the same object under the type this unit uses
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0

inline unsigned char GetVersion(D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->nTableIndex; }
inline D2UnitStrc* GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}
inline D2UnitStrc* GetCaster(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
        return GetOwner(pGame, pUnit);
    return pUnit;
}

inline D2UnitStrc* GetOwner2(D2CurseArgStrc* pArgs, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pArgs->pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}
inline D2UnitStrc* GetCaster(D2CurseArgStrc* pArgs)
{
    D2UnitStrc* pUnit = pArgs->pUnit;
    if (pUnit && pUnit->dwUnitType == 3)
        return GetOwner2(pArgs, pUnit);
    return pUnit;
}
void SUNIT_SetAlignment(D2UnitStrc* pUnit, unsigned char nAlignment, int bSet);   // 0x000000014032E850
// iblis: differs the same object under the type this unit uses
void sub_00000001403EABE0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nType);   // 0x00000001403EABE0

typedef int (*CURSECALLBACK)(D2UnitStrc* pUnit, void* pArg);
struct D2DamageStrc;
struct DamageCallbackStorage;
struct DamageAllocator;

union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged); // 0x000000014005EF70
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage); // 0x000000014034D310
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage); // 0x000000014034EBA0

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
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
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
            DamageAllocator* const pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct Damage_14034DCB0
{
    Damage_14034DCB0(const Damage_14034DCB0& other);   // 0x000000014034DCB0

    int dwHitFlags;                         // 0x00
    unsigned short wResultFlags;            // 0x04
    char unk0x06[0x12];
    int nTickCount;                         // 0x18
    char unk0x1C[0x24];
    DamageList damageList;
    char aOtherFields[0x100];
    DamageCallbackStorage callback;
};

void SKILLS_RemoveStateAndRefreshPassives(unsigned char nVersion, D2UnitStrc* pUnit, int nState, StatList* pStatList);   // 0x0000000140363150
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
void STATLIST_FreeStatList(unsigned char nVersion, StatList* pStatList);   // 0x000000014020D610
// iblis: differs the same object under the type this unit uses
StatList* sub_000000014020EC20(D2UnitStrc* pUnit, int nState);   // 0x000000014020EC20
// iblis: differs the same object under the type this unit uses
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x000000014023A360
// iblis: differs the same object under the type this unit uses
#include <string.h>
struct StatList
{
    char p00[0x1C];
    int flags;                             // 0x1C
};
struct D2DamageCurseStrc
{
    Damage_14034DCB0 tDamage;               // 0x000
    int nOverlay;                           // 0x180
    int n184;                               // 0x184
    const D2SkillsTxt* pSkillsTxtRecord;    // 0x188
    int nSkillId;                           // 0x190
    int nSkillLevel;                        // 0x194
};
struct D2AuraCallbackStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    char p10[8];
    D2DamageCurseStrc* pArgs;               // 0x18
};

// Hits one unit in range with the skill's damage: puts the skill's state on it first, with the skill's stats, and
// refreshes that state's stat list afterwards.
// 0x000000014040BC90
int sub_000000014040BC90(D2AuraCallbackStrc* pCallback, D2UnitStrc* pTarget)
{
    const D2DamageCurseStrc* pArgs = pCallback->pArgs;
    const short nState = pArgs->pSkillsTxtRecord->wAuraTargetState;
    if (nState > 0 && nState <= DATATBLS_GetDataTables(pCallback->pGame->nItemsTxtVersion)->nStatesTxtRecordCount)
    {
        const int nStat = pArgs->pSkillsTxtRecord->wAuraStat[0];
        D2CurseStrc tCurse;
        memset(&tCurse.nDuration, 0, 8);
        D2UnitStrc* pOwner = pCallback->pOwner;
        const unsigned int nCalc = pArgs->pSkillsTxtRecord->dwAuraStatCalc[0];
        const int nSkill = pArgs->nSkillId;
        tCurse.pStateRemoveCallback = nullptr;
        const int nLevel = pArgs->nSkillLevel;
        tCurse.nSkillLevel = nLevel;
        tCurse.pUnit = pOwner;
        tCurse.pTarget = pTarget;
        tCurse.nSkill = nSkill;
        tCurse.nState = nState;
        tCurse.nStat = nStat;
        tCurse.nStatValue = sub_000000014040F240(nullptr, pTarget, nStat, sub_000000014028D240(pCallback->pGame->nItemsTxtVersion, pOwner, nCalc, nSkill, nLevel));
        StatList* pStatList = ApplyState(&tCurse);
        if (!pStatList)
            return 0;
        const int nFirstStat = tCurse.nStat;
        for (int i = 1; i < 6; ++i)
        {
            if (pArgs->pSkillsTxtRecord->wAuraStat[i] >= 0 && pArgs->pSkillsTxtRecord->wAuraStat[i] < DATATBLS_GetDataTables(pCallback->pGame->nItemsTxtVersion)->nItemStatCostTxtRecordCount)
            {
                const int nValue = sub_000000014040F240(nullptr, pTarget, nFirstStat, sub_000000014028D240(pCallback->pGame->nItemsTxtVersion, pCallback->pOwner, pArgs->pSkillsTxtRecord->dwAuraStatCalc[i], pArgs->nSkillId, pArgs->nSkillLevel));
                if (nValue)
                    STATLIST_SetStatValue(pCallback->pGame->nItemsTxtVersion, pStatList, pArgs->pSkillsTxtRecord->wAuraStat[i], nValue, 0);
            }
        }
    }
    Damage_14034DCB0 tDamage(pArgs->tDamage);
    SUNITDMG_ExecuteEvents(pCallback->pGame, pCallback->pOwner, pTarget, 1, reinterpret_cast<D2DamageStrc*>(&tDamage));
    SUNITDMG_ExecuteMissileDamage(pCallback->pGame, pCallback->pOwner, pTarget, reinterpret_cast<D2DamageStrc*>(&tDamage));
    StatList* pStatList = sub_000000014020EC20(pTarget, nState);
    if (pStatList)
    {
        SKILLS_RemoveStateAndRefreshPassives(pCallback->pGame->nItemsTxtVersion, pTarget, nState, pStatList);
        sub_000000014020D2B0(GetVersion(pTarget), pStatList);
        if (pStatList->flags >= 0)
            STATLIST_FreeStatList(pCallback->pGame->nItemsTxtVersion, pStatList);
    }
    if (pArgs->nOverlay > 0 && pArgs->nOverlay < DATATBLS_GetDataTables(pCallback->pGame->nItemsTxtVersion)->nOverlayTxtRecordCount)
        UNITS_SetOverlay(pTarget, pArgs->nOverlay);
    return 1;
}
