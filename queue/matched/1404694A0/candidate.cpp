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
    char unk0x90[0x94];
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
    int nStatesTxtRecordCount;                // 0x2D0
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

inline unsigned char UNITS_GetItemsTxtVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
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

struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610

inline int SKILLS_Calc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

struct Game;
struct Unit;
struct Damage_1403B5C20;
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x17];
    int nSkillId;                             // 0x18
    char unk0x1C[0x1C];
    UnitEvent* next;                        // 0x38
};
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020

inline void D2GAME_EVENTS_DeleteWithParam(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nSkillId)
{
    if (!pUnit)
        return;
    UnitEvent* pEvent = pUnit->pLinkedUnits;
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->next;
        if (pEvent->type == nEventType && (!nSkillId || pEvent->nSkillId == nSkillId))
            sub_0000000140335020(pGame, pEvent);
        pEvent = pNext;
    }
}

struct Record_1401B7560
{
    char unk0x00[0x25];
    unsigned char nFlags25;                 // 0x25
    char unk0x26[0x4A];
    unsigned int dwAuraFilter;              // 0x70
    char unk0x74[0x10];
    int auraRange;                          // 0x84
    char unk0x88[0x18];
    short nState;                           // 0xA0
    char unk0xA2[0xE4];
    unsigned short wResultFlags;            // 0x186
    unsigned int dwHitFlags;                // 0x188
    char unk0x18C[0x38];
    int nPeriodicDelay;                     // 0x1C4
};
struct OptionalArea
{
    char aArea[0x18];                       // 0x00
    bool bPresent;                          // 0x18

    OptionalArea() : bPresent(false) {}
};
struct List;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nState);   // 0x000000014029D380
struct Unit_140254A60;
struct Entry_140254A60;
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nState);   // 0x0000000140254A60
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char nVersion, List* pList);   // 0x0000000140253270
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nSkillId, int nExtra, int nFlags);   // 0x0000000140336310
int sub_00000001403B5C20(Unit* pUnit, Damage_1403B5C20* pDamage, int nSkillId, int nSkillLevel);   // 0x00000001403B5C20
void sub_00000001403B5D90(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x00000001403B5D90
int ApplyArea(Game* pGame, Unit* pUnit, int nX, int nY, int nRange, D2DamageStrc* pDamage, int nFilter, const OptionalArea& tArea);   // 0x00000001403AD930

inline int SKILLS_GetPeriodicDelay(D2GameStrc* pGame, int nSkillId)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    return pSkillsTxt->nPeriodicDelay;
}

inline void SKILLS_RemoveState(D2GameStrc* pGame, D2UnitStrc* pUnit, int nState)
{
    if (D2StatListStrc* pList = reinterpret_cast<D2StatListStrc*>(sub_0000000140254A60(reinterpret_cast<Unit_140254A60*>(pUnit), nState)))
    {
        sub_0000000140252850(UNITS_GetItemsTxtVersion(pUnit), pList);
        if (pList->dwFlags >= 0)
            STATLIST_FreeStatList(pGame->nItemsTxtVersion, reinterpret_cast<List*>(pList));
    }
}

// The periodic turn of an aura that strikes everything in its range, and the event for the next one; a unit without the state, or one in town, stops.
// 0x00000001404694A0
int sub_00000001404694A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
    {
        D2GAME_EVENTS_DeleteWithParam(pGame, pUnit, 5, nSkillId);
        return 0;
    }
    if (nSkillId < 0 || nSkillLevel <= 0)
    {
        D2GAME_EVENTS_DeleteWithParam(pGame, pUnit, 5, nSkillId);
        return 0;
    }
    if (pSkillsTxt->nState < 0 || pSkillsTxt->nState >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount)
    {
        D2GAME_EVENTS_DeleteWithParam(pGame, pUnit, 5, nSkillId);
        return 0;
    }
    if (!sub_000000014029D380(pUnit, pSkillsTxt->nState))
    {
        D2GAME_EVENTS_DeleteWithParam(pGame, pUnit, 5, nSkillId);
        return 0;
    }
    if (!(pSkillsTxt->nFlags25 & 1) && UNITS_IsInTown(pUnit))
    {
        SKILLS_RemoveState(pGame, pUnit, pSkillsTxt->nState);
        sub_000000014029D1C0(pUnit, pSkillsTxt->nState, 0);
        D2GAME_EVENTS_DeleteWithParam(pGame, pUnit, 5, nSkillId);
        return 0;
    }
    const int nRange = SKILLS_Calc(pGame, pUnit, pSkillsTxt->auraRange, nSkillId, nSkillLevel);
    if (nRange <= 0)
    {
        D2GAME_EVENTS_DeleteWithParam(pGame, pUnit, 5, nSkillId);
        return 0;
    }
    const int nNextFrame = pGame->dwGameFrame + SKILLS_GetPeriodicDelay(pGame, nSkillId);
    unsigned int nOwnerGUID;
    if (!pUnit)
    {
        nOwnerGUID = -1;
    }
    else
    {
        D2GAME_EVENTS_DeleteWithParam(pGame, pUnit, 5, nSkillId);
        nOwnerGUID = pUnit->dwOwnerGUID;
    }
    Event(pGame, pUnit, 5, nNextFrame, nullptr, nSkillId, nSkillLevel, nOwnerGUID);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom || DUNGEON_IsTownLevel(pRoom->data->pLevel->nLevelId))
        return 0;
    D2DamageStrc tDamage = {};
    sub_00000001403B5D90(pUnit, &tDamage, nSkillId, nSkillLevel);
    sub_00000001403B5C20(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Damage_1403B5C20*>(&tDamage), nSkillId, nSkillLevel);
    tDamage.wResultFlags |= pSkillsTxt->wResultFlags;
    tDamage.dwHitFlags |= pSkillsTxt->dwHitFlags;
    ApplyArea(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), 0, 0, nRange, &tDamage, pSkillsTxt->dwAuraFilter, OptionalArea());
    return 1;
}
