#include "D2Assert.h"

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
    unsigned int dwHitFlags;                // 0x00
    unsigned short wResultFlags;            // 0x04
    unsigned short wExtra;                  // 0x06
    int aDamage[14];                        // 0x08
    DamageList damageList;                  // 0x40
    int aOtherFields[16];                   // 0x118
    DamageCallbackStorage callback;         // 0x158
};

struct D2UnitStrc;
struct UnitEvent;
struct D2CombatStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    int nState;                             // 0x20
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x78];
    D2CombatStrc* pCombat;                  // 0x108
    char unk0x110[0x14];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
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

struct D2LevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

inline bool DUNGEON_IsTownLevel(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    default:
        return false;
    }
}

inline bool UNITS_IsInTown(D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    int bInTown = 0;
    if (pRoom)
        bInTown = DUNGEON_IsTownLevel(pRoom->data->pLevel->nLevelId);
    return bInTown;
}

struct D2CombatStrc
{
    D2GameStrc* pGame;                      // 0x000
    int dwAttackerType;                     // 0x008
    int dwAttackerId;                       // 0x00C
    int dwDefenderType;                     // 0x010
    int dwDefenderId;                       // 0x014
    D2DamageStrc tDamage;                   // 0x018
    D2CombatStrc* pNext;                    // 0x198
};
struct Record_1401B7560
{
    char unk0x00[0x29];
    unsigned char nFlags29;                 // 0x29
    char unk0x2A[0x76];
    short nState;                           // 0xA0
    char unk0xA2[0xE4];
    unsigned short wResultFlags;            // 0x186
    unsigned int dwHitFlags;                // 0x188
    int nEffectParam;                       // 0x18C
    int aCalcs[4];                          // 0x190
    char unk0x1A0[0xE4];
    unsigned char nElement;                // 0x284
};
struct GamePrefix;
struct Game;
struct Object_1402019A0;
struct Unit;
struct StatList;
struct Record;
struct Damage_1403B5C20;
struct Unit_140254A60;
struct Entry_140254A60;
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nState);   // 0x0000000140254A60
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
// iblis: differs the callback gets the data version first: 0x00000001403AEE60, passed here, is recorded with that parameter
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140292CD0
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x000000014029D1C0
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
struct Game_14046F800;
void RefreshEvents(Game_14046F800* pGame, Object_1402019A0* pUnit, int nArg3, int nArg4);   // 0x0000000140379610
unsigned short SUNITDMG_GetResultFlags(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014039BD10
struct Damage;
void SUNITDMG_AllocCombat(Game* pGame, Unit* pAttacker, Unit* pDefender, Damage* pDamage, unsigned char nSrcDam);   // 0x000000014039BF90
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nVersion, D2UnitStrc* pUnit, int nState, StatList* pStatList);   // 0x00000001403AEE60
int sub_00000001403B5C20(Unit* pUnit, Damage_1403B5C20* pDamage, int nSkillId, int nSkillLevel);   // 0x00000001403B5C20
void sub_00000001403B6710(Object_1402019A0* pUnit, int nDelay, int nSkillId);   // 0x00000001403B6710
void sub_0000000140466D20(Unit* pUnit, StatList* pList, Record* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x0000000140466D20

inline int SKILLS_Calc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

inline D2DamageStrc* SUNITDMG_GetCombatDamage(D2UnitStrc* pAttacker, D2UnitStrc* pDefender)
{
    if (!pAttacker)
        return nullptr;
    for (D2CombatStrc* pCombat = pAttacker->pCombat; pCombat; pCombat = pCombat->pNext)
    {
        if (pCombat->dwAttackerType == pAttacker->dwUnitType && pCombat->dwAttackerId == pAttacker->dwUnitId
            && pCombat->dwDefenderType == pDefender->dwUnitType && pCombat->dwDefenderId == pDefender->dwUnitId)
            return &pCombat->tDamage;
    }
    return nullptr;
}

inline void SKILLS_ApplyState(D2GameStrc* pGame, D2UnitStrc* pUnit, Record_1401B7560* pSkillsTxt, int nSkillId, int nSkillLevel)
{
    if (pSkillsTxt->nState < 0 || pSkillsTxt->nState >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount)
        return;
    D2StatListStrc* pStatList = reinterpret_cast<D2StatListStrc*>(sub_0000000140254A60(reinterpret_cast<Unit_140254A60*>(pUnit), pSkillsTxt->nState));
    if (!pStatList)
    {
        pStatList = AllocState(4, 0, !pUnit ? 6 : pUnit->dwUnitType, !pUnit ? 0xFFFFFFFF : pUnit->dwUnitId);
        if (!pStatList)
            return;
        pStatList->nState = pSkillsTxt->nState;
        Merge(pUnit, pStatList, 1);
        sub_0000000140255AD0(pStatList, reinterpret_cast<void(*)(unsigned char, D2UnitStrc*, int, D2StatListStrc*)>(SKILLS_RemoveStateAndRefreshPassives));
    }
    sub_000000014029D1C0(pUnit, pSkillsTxt->nState, 1);
    sub_0000000140466D20(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<StatList*>(pStatList), reinterpret_cast<Record*>(pSkillsTxt), nSkillId, nSkillLevel);
}

// Strikes the target with the skill's damage and leaves the skill's state on the unit; the length of the first calculation is set as a delay.
// 0x000000014046E940
int sub_000000014046E940(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, Record_1401B7560* pSkillsTxt, int nSkillId, int nSkillLevel, int nRangeOffset, unsigned char nSrcDam, bool bDelay)
{
    if (bDelay)
    {
        const int nDelay = SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[2], nSkillId, nSkillLevel);
        if (nDelay)
        {
            sub_00000001403B6710(reinterpret_cast<Object_1402019A0*>(pUnit), nDelay, nSkillId);
            RefreshEvents(reinterpret_cast<Game_14046F800*>(reinterpret_cast<Game*>(pGame)), reinterpret_cast<Object_1402019A0*>(pUnit), 0, 0);
        }
    }
    if (pTarget)
    {
        if (UNITS_IsInTown(pTarget))
            return 0;
        D2DamageStrc tDamage = {};
        const bool bAlwaysHit = pSkillsTxt->nFlags29 & 1;
        const int nToHit = SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel);
        tDamage.wResultFlags = SUNITDMG_GetResultFlags(reinterpret_cast<GamePrefix*>(pGame), pUnit, pTarget, nToHit, bAlwaysHit, nRangeOffset);
        if (tDamage.wResultFlags & 1)
        {
            tDamage.wResultFlags |= pSkillsTxt->wResultFlags;
            tDamage.dwHitFlags |= pSkillsTxt->dwHitFlags;
            if (pSkillsTxt->nEffectParam)
                tDamage.aOtherFields[11] = pSkillsTxt->nEffectParam;
            tDamage.aDamage[5] = SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[0], nSkillId, nSkillLevel);
            if (pSkillsTxt->nElement > 0)
            {
                tDamage.aOtherFields[13] = SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[3], nSkillId, nSkillLevel);
                if (tDamage.aOtherFields[13] > 0)
                    reinterpret_cast<unsigned char*>(&tDamage.aOtherFields[12])[1] = pSkillsTxt->nElement;
            }
            sub_00000001403B5C20(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Damage_1403B5C20*>(&tDamage), nSkillId, nSkillLevel);
        }
        SUNITDMG_AllocCombat(reinterpret_cast<Game*>(reinterpret_cast<GamePrefix*>(pGame)), reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Unit*>(pTarget), reinterpret_cast<Damage*>(&tDamage), nSrcDam);
        if (D2DamageStrc* pDamage = SUNITDMG_GetCombatDamage(pUnit, pTarget))
        {
            const int nExtra = SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[1], nSkillId, nSkillLevel) << 8;
            pDamage->aDamage[4] += nExtra;
            pDamage->aOtherFields[7] += nExtra;
        }
    }
    SKILLS_ApplyState(pGame, pUnit, pSkillsTxt, nSkillId, nSkillLevel);
    return 1;
}
