#include "D2Assert.h"
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_14032BC80
{

// Actual verified hash-bucket helper; internal noinline linkage exposes preserved registers. Compared independently if target matches.
namespace {
// Returns the head of the unit hash bucket for a unit type and GUID (128 buckets per type), or null for an unknown
// type. The game keeps the lists in the order players, monsters, objects, items, missiles.
struct D2UnitStrc;
struct D2GameStrc
{
    char _unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
    D2UnitStrc* pSpecialList;         // 0x3630, proved by current caller
};

__declspec(noinline)
// 0x000000014032BC10
static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

struct D2UnitStrc {char unknown00[8];int dwUnitId;char unknown0c[0x158-0xc];D2UnitStrc* nextBucket;};
// Uses the actual generic helper above, preserving its proven R8 GUID value across the call.
// 0x000000014032BC80
static __declspec(noinline) D2UnitStrc* sub_000000014032BC80(D2GameStrc* game,int type,int id){D2_ASSERT(game);D2UnitStrc** list;if(type==5)list=&game->pSpecialList;else list=sub_000000014032BC10(type,game,static_cast<unsigned>(id));if(list){for(auto unit=*list;unit;unit=unit->nextBucket)if(unit->dwUnitId==id)return unit;}return nullptr;}
}

template<class A0, class A1, class A2> __forceinline D2UnitStrc* Call(A0&& a0, A1&& a1, A2&& a2)
{
    return sub_000000014032BC80((D2GameStrc*)a0, (int)a1, (int)a2);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_1402EEED0
{

struct HeapAllocator { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct D2AiNode { D2AiNode* pNext; D2AiNode* pPrevious; };
struct D2MonsterAiStrc { char unknown[0x50]; D2AiNode* pHead; D2AiNode* pTail; };
struct D2MonsterDataStrc { char unknown[0x30]; D2MonsterAiStrc* pAi; };
struct D2UnitStrc { int dwUnitType; char unknown[0x10-4]; D2MonsterDataStrc* pMonsterData; };
// 0x00000001402EEED0
static __declspec(noinline) void sub_00000001402EEED0(void* pUnused, D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData || !pUnit->pMonsterData->pAi) return;
    D2MonsterAiStrc* pAi = pUnit->pMonsterData->pAi;
    D2AiNode* pNode = pAi->pHead;
    if (!pNode) return;
    if (pNode != pNode->pNext)
    {
        if (pAi->pTail == pNode) pAi->pTail = pNode->pNext;
        pAi->pHead = pNode->pNext;
        pNode->pPrevious->pNext = pNode->pNext;
        pNode->pNext->pPrevious = pNode->pPrevious;
    }
    else { pAi->pTail = nullptr; pAi->pHead = nullptr; }
    sub_000000014075F1C0();
    reinterpret_cast<HeapAllocator*>((char*)&allocator)->Free(pNode);
}

template<class A0, class A1> __forceinline void Call(A0&& a0, A1&& a1)
{
    sub_00000001402EEED0((void*)a0, (D2UnitStrc*)a1);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_1403D47E0
{

struct D2GameStrc {
    unsigned char reserved[368];
    unsigned int frame;
};
struct UnitEvent {
    unsigned char type;
    int frame;
    unsigned char reserved[48];
    UnitEvent* next;
};
struct D2UnitStrc {
    int type, classId, id, mode;
    unsigned char reserved[312];
    UnitEvent* events;
};
void EVENT_SetEvent(D2GameStrc*, D2UnitStrc*, int, unsigned int, int, int, int); // 0x1402EC310

void sub_00000001402EB5B0(D2GameStrc*, UnitEvent*); // 0x1402EB5B0

struct ModeChange {
    void* reserved0;
    void* reserved1;
    D2UnitStrc* unit;
    void* extra0;
    void* extra1;
    void* extra2;
};
void sub_000000014038CB80(D2UnitStrc*, int, ModeChange*); // 0x14038CB80
void D2GAME_ModeChange(D2GameStrc*, ModeChange*, int); // 0x14038C4A0

// 0x1403D47E0
static __declspec(noinline) void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay)
{
    if (!delay)
        delay = 1;
    if (!unit || unit->mode != 1) {
        ModeChange change;
        sub_000000014038CB80(unit, 1, &change);
        change.unit = unit;
        D2GAME_ModeChange(game, &change, 1);
    }
    if (unit) {
        UnitEvent* next;
        for (UnitEvent* event = unit->events; event; event = next) {
            next = event->next;
            if (event->type == 2)
                sub_00000001402EB5B0(game, event);
        }
    }
    EVENT_SetEvent(game, unit, 2, game->frame + delay, 0, 0, 0);
}

template<class A0, class A1, class A2> __forceinline void Call(A0&& a0, A1&& a1, A2&& a2)
{
    sub_00000001403D47E0((D2GameStrc*)a0, (D2UnitStrc*)a1, (int)a2);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_14023C6E0
{

typedef unsigned char uint8_t;

struct Record_1400670E0
{
    char aUnk00[0x32];
    short nBaseId;                     // 0x32
    char aUnk34[0x1FC - 0x34];
};

struct D2DataTablesStrc
{
    char unk0x00[0xF58];
    Record_1400670E0* pRecords_F58;        // 0xF58
    int nRecords_F58;                      // 0xF60
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x1BD - 0x08];
    uint8_t nVersion;                       // 0x1BD
};

Record_1400670E0* sub_00000001400670E0(uint8_t nVersion, int nId);   // 0x00000001400670E0
int UNITS_GetMeleeRange(D2UnitStrc* pUnit);   // 0x000000014023BB60
int sub_00000001402817F0(D2UnitStrc* first, D2UnitStrc* second);   // 0x00000001402817F0
struct Unit;
int sub_000000014023BF10(Unit*, Unit*, int);   // 0x000000014023BF10

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// The base class of a monster: its own class when it has no base. -1 when out of range.
inline int GetBaseMonster(D2UnitStrc* pUnit, uint8_t nVersion)
{
    int nClass = pUnit->dwClassId;
    Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nVersion, nClass);
    if (pRecord)
        nClass = pRecord->nBaseId;
    if (nClass >= 0 && nClass < DATATBLS_GetDataTables(nVersion)->nRecords_F58)
        return nClass;
    return -1;
}

// Whether two units are in melee range of each other; tells how far away the first one reaches.
// 0x000000014023C6E0
static __declspec(noinline) int sub_000000014023C6E0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nRangeBonus, int* pRange)
{
    if (!pTarget || !pUnit)
        return 0;
    const uint8_t nVersion = pUnit->nVersion;
    if (pTarget->dwUnitType == 1)
    {
        switch ((short)GetBaseMonster(pTarget, nVersion))
        {
        case 258:
        case 261:
            if (pRange)
                *pRange = UNITS_GetMeleeRange(pUnit) + 8;
            {
                int nDistance = sub_00000001402817F0(pUnit, pTarget);
                if (UNITS_GetMeleeRange(pUnit) + 8 > nDistance)
                    return 1;
            }
            break;
        }
    }
    int nRange = UNITS_GetMeleeRange(pUnit) + nRangeBonus + 1;
    int nDistance = sub_00000001402817F0(pUnit, pTarget);
    if (pRange)
        *pRange = nRange;
    if (nDistance > 0 && nRange < nDistance)
        return 0;
    if (nDistance <= 0)
        return 1;
    return sub_000000014023BF10((Unit*)pUnit, (Unit*)pTarget, 0x804) == 0;
}

template<class A0, class A1, class A2, class A3> __forceinline int Call(A0&& a0, A1&& a1, A2&& a2, A3&& a3)
{
    return sub_000000014023C6E0((D2UnitStrc*)a0, (D2UnitStrc*)a1, (int)a2, (int*)a3);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_14038CB80
{

typedef unsigned char uint8_t;

extern "C" void* __cdecl memset(void* pDest, int nValue, size_t nSize);

struct Record_1400670E0;

struct Linked_140067150
{
    char unk0x000[0x104];
    unsigned char aFlags[0x24];             // 0x104
};

struct Holder_14038CB80
{
    char unk0x00[0x18];
    void* pCurrent;                         // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x100 - 0x008];
    Holder_14038CB80* pHolder;              // 0x100
    char unk0x108[0x12C - 0x108];
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x1BD - 0x130];
    uint8_t tableIndex;                     // 0x1BD
};

struct SlotRule_14038CB80
{
    int bAlways;                            // 0x00
    int bNever;                             // 0x04
    int bByFlag;                            // 0x08
};

struct ModeChange
{
    int nSlot;                              // 0x00
    int nValue;                             // 0x04
    D2UnitStrc* pUnit;                      // 0x08
    char unk0x10[0x21 - 0x10];
    uint8_t nState;                         // 0x21
    char unk0x22[0x29 - 0x22];
    uint8_t bDone;                          // 0x29
    char unk0x2A[0x30 - 0x2A];
};

extern SlotRule_14038CB80 g_0000000141646380[];   // 0x0000000141646380
extern int g_dwBitMasks[];   // 0x0000000141578EC0

Record_1400670E0* sub_00000001400670E0(uint8_t nVersion, int nId);   // 0x00000001400670E0
Linked_140067150* sub_0000000140067150(uint8_t nVersion, int nIndex);   // 0x0000000140067150

inline int HasClassFlag_14038CB80(D2UnitStrc* pUnit, int nFlag)
{
    Linked_140067150* pLinked = sub_0000000140067150(pUnit->tableIndex, pUnit->dwClassId);
    if (!pLinked)
        return 0;
    return pLinked->aFlags[nFlag >> 3] & g_dwBitMasks[nFlag & 7];
}

// Starts the state of one of a unit's 16 slots: clears it, then marks it 101 when the slot's rule says it is
// always on, or when the rule goes by the unit's class flags and the class has that slot's flag set; else 100.
// 0x000000014038CB80
static __declspec(noinline) void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, ModeChange* pState)
{
    D2_ASSERT(nSlot < 16);
    D2_ASSERT(pState);
    D2_ASSERT(pUnit);

    if (pUnit->pHolder)
        pUnit->pHolder->pCurrent = nullptr;
    pUnit->dwOwnerGUID = -1;

    memset(pState, 0, sizeof(*pState));
    pState->nSlot = nSlot;
    pState->pUnit = pUnit;

    sub_00000001400670E0(pUnit->tableIndex, (short)pUnit->dwClassId);

    int nState = 100;
    if (g_0000000141646380[nSlot].bAlways
        || !g_0000000141646380[nSlot].bNever && g_0000000141646380[nSlot].bByFlag && HasClassFlag_14038CB80(pUnit, nSlot))
    {
        nState = 101;
    }
    pState->nState = nState;
    pState->bDone = 0;
}

template<class A0, class A1, class A2> __forceinline void Call(A0&& a0, A1&& a1, A2&& a2)
{
    sub_000000014038CB80((D2UnitStrc*)a0, (int)a1, (ModeChange*)a2);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x140ED8FD0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1403A9280 {
struct Object_1403A9280;
struct Object_1403A9280
{
    unsigned int n00;                   // 0x00
    unsigned int n04;                   // 0x04
    int n08;                            // 0x08
};

static __forceinline unsigned int SEED_RollRandomNumber(Object_1403A9280* pArg1)
{
    unsigned long long pLocal1 = ((unsigned long long)pArg1->n00 * 0x6AC690C5 + (unsigned long long)pArg1->n04);
    pArg1->n04 = *(unsigned int*)((char*)&pLocal1 + 4);
    pArg1->n00 = *(unsigned int*)((char*)&pLocal1 + 0);
    return pArg1->n00;
}

}
namespace dbg_140491090 {
struct D2SeedStrc;

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* a0) { return (unsigned int)dbg_1403A9280::SEED_RollRandomNumber((dbg_1403A9280::Object_1403A9280*)a0); }

static __forceinline int sub_0000000140491090(D2SeedStrc* pArg1, int nArg2)
{
    if (nArg2 <= 0)
        return 0;
    if (nArg2 & nArg2 - 1)
        return SEED_RollRandomNumber(pArg1) % nArg2;
    else
        return SEED_RollRandomNumber(pArg1) & nArg2 - 1;
}

}
namespace dbg_1409F4D40 {
#define BC_ASSERT(...) ((void)0)
struct D2SeedStrc { unsigned int nLowSeed; unsigned int nHighSeed; };
struct UNIT { unsigned char pad0000[0x28]; D2SeedStrc pSeed; };
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    return &hUnit->pSeed;
}
#undef BC_ASSERT
}
namespace dbg_1409F3900 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x124];
    unsigned int dwFlags;                   // 0x124
};

static __forceinline int UnitTestFlag(UNIT* hUnit, unsigned int dwMask)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return (hUnit->dwFlags & dwMask) != 0;
}
#undef BC_ASSERT
}
namespace dbg_1409F3980 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x000[0x128];
    unsigned int dwFlags;                            // +0x128
};

static __forceinline int sub_00000001409F3980(UNIT* hUnit, unsigned int dwMask)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
    {
        return 0;
    }

    return (hUnit->dwFlags & dwMask) != 0;
}
#undef BC_ASSERT
}
namespace dbg_1409F3CD0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    int dwUnitType;                          // +0x00
};

static __forceinline int UnitGetType(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
}
#undef BC_ASSERT
}
namespace dbg_1409F3EF0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0xC];
    int dwAnimMode;                          // +0x0C
};

static __forceinline unsigned int UnitGetMode(const UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->dwAnimMode;
}
#undef BC_ASSERT
}
namespace dbg_1409F67C0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT;

static __forceinline int sub_00000001409F3900(void* a0, int a1) { return dbg_1409F3900::UnitTestFlag((dbg_1409F3900::UNIT*)a0, (unsigned int)a1); }
static __forceinline int sub_00000001409F3980(UNIT* a0, unsigned int a1) { return dbg_1409F3980::sub_00000001409F3980((dbg_1409F3980::UNIT*)a0, (unsigned int)a1); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline unsigned int UNITS_GetUnitMode(UNIT const* a0) { return (unsigned int)dbg_1409F3EF0::UnitGetMode((const dbg_1409F3EF0::UNIT*)a0); }

static __forceinline int UnitIsDead(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 1;
    if (sub_00000001409F3900(hUnit, 0x10000))
        return 1;
    switch (UnitGetType(hUnit))
    {
    case 1:
        switch ((int)UNITS_GetUnitMode((UNIT const*)hUnit))
        {
        case 0:
        case 12:
            return 1;
        }
        return 0;
    case 0:
        switch ((int)UNITS_GetUnitMode((UNIT const*)hUnit))
        {
        case 0:
        case 17:
            return 1;
        }
        return 0;
    }
    if (sub_00000001409F3980(hUnit, 0x4000000))
        return 1;
    return 0;
}
#undef BC_ASSERT
}
namespace dbg_140B95BA0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MONSTER = 1,
};
struct D2AiControlStrc;
struct Object_140B95BA0;
struct UNIT;
struct Object_140B95BA0
{
    char _unk0x00[0x30];
    void* p30;                              // 0x30
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140B95BA0* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline D2AiControlStrc* CMNACCESS_GetMonsterUnk30(UNIT* hUnit)
{
    BC_ASSERT(hUnit && UnitGetType(hUnit) == UNIT_MONSTER);
    if (!hUnit || UnitGetType(hUnit) != 1)
        return nullptr;
    UNIT* pLocal1 = hUnit;
    BC_ASSERT_TEXT(pLocal1->pMonsterData, "ptUnit->uTypeData.ptMonsterInfo");
    if (!pLocal1->pMonsterData)
        return nullptr;
    BC_ASSERT_TEXT(pLocal1->pMonsterData->p30, "ptUnit->uTypeData.ptMonsterInfo->tUser.tServer.hAi");
    return (D2AiControlStrc*)pLocal1->pMonsterData->p30;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140CC5540 {
struct UNIT;
struct D2AiControlStrc
{
    char _unk0x00[0x50];
    void* p50;                              // 0x50
};

static __forceinline D2AiControlStrc* CMNACCESS_GetMonsterUnk30(UNIT* a0) { return (D2AiControlStrc*)dbg_140B95BA0::CMNACCESS_GetMonsterUnk30((dbg_140B95BA0::UNIT*)a0); }

static __forceinline void* sub_0000000140CC5540(UNIT* pArg1)
{
    D2AiControlStrc* pLocal1 = CMNACCESS_GetMonsterUnk30(pArg1);
    if (!pLocal1)
        return nullptr;
    return pLocal1->p50;
}

}
namespace dbg_140CC8380 {
struct D2GameStrc;
struct UNIT;

int AITACTICS_MoveToTarget(D2GameStrc* pGame, UNIT* pUnit, UNIT* pTarget, int nPathType, int nTargetX, int nTargetY, unsigned char nFlags, unsigned short nSteps);   // 0x00000001403D4A30
// iblis: differs the debug build's source gives it this prototype

static __forceinline int sub_0000000140CC8380(D2GameStrc* pGame, UNIT* pUnit, UNIT* pTarget, unsigned short nSteps)
{
    return AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 2, 0, 0, 1, nSteps);
}

}
namespace dbg_140CC9740 {
struct D2GameStrc;
struct UNIT;

struct D2MonsterModeEvent
{
    int nMode;                                         // +0x00
    UNIT* pUnit;                                 // +0x08
    UNIT* pOwner;                                // +0x10
    int nX;                                            // +0x18
    int nY;                                            // +0x1C
    long long nUnk20;                                  // +0x20
    long long nUnk28;                                  // +0x28
};

struct D2UnitStrc;
struct ModeChange;
static __forceinline void Ask_sub_000000014038CB80(D2UnitStrc* a0, int a1, ModeChange* a2) { ::Known_14038CB80::Call(a0, a1, a2); }
static __forceinline void Call_sub_000000014038CB80(UNIT* a0, int a1, D2MonsterModeEvent* a2) { Ask_sub_000000014038CB80((D2UnitStrc*)a0, a1, (ModeChange*)a2); }
struct D2GameStrc;
struct ModeChange;
void D2GAME_ModeChange(D2GameStrc*, ModeChange*, int);   // 0x000000014038C4A0
static __forceinline void Call_D2GAME_ModeChange(D2GameStrc* a0, D2MonsterModeEvent* a1, int a2) { D2GAME_ModeChange((D2GameStrc*)a0, (ModeChange*)a1, a2); }

static __forceinline void sub_0000000140CC9740(D2GameStrc* pGame, UNIT* pUnit, int nMode, UNIT* pTarget)
{
    D2MonsterModeEvent tEvent;
    Call_sub_000000014038CB80(pUnit, nMode, &tEvent);
    tEvent.pOwner = pTarget;
    Call_D2GAME_ModeChange(pGame, &tEvent, 1);
}

}
struct D2GameStrc;
struct D2SeedStrc;
struct Object_140C9ED20;
struct Object_140ED8FD0;
struct Object_140ED8FD0_1;
struct Object_140ED8FD0_2;
struct UNIT;
struct Object_140ED8FD0_2
{
    char _unk0x00[0x10];
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
};
struct Object_140ED8FD0_1
{
    char _unk0x00[0x90];
    short an90[1];                          // 0x90
    char _unk0x92[0x4];
    short an96[1];                          // 0x96
    char _unk0x98[0x4];
    short an9C[1];                          // 0x9C
    char _unk0x9E[0x4];
    short anA2[1];                          // 0xA2
};
struct Object_140ED8FD0
{
    char _unk0x00[0x10];
    UNIT* p10;                              // 0x10
    char _unk0x18[0x8];
    int n20;                                // 0x20
    int n24;                                // 0x24
    Object_140ED8FD0_1* p28;                // 0x28
    char _unk0x30[0x8];
    unsigned char n38;                      // 0x38
};
struct Object_140C9ED20
{
    char _unk0x00[0x170];
    int n170;                               // 0x170
};

static __forceinline int sub_0000000140491090(void* a0, int a1) { return dbg_140491090::sub_0000000140491090((dbg_140491090::D2SeedStrc*)a0, a1); }
struct D2UnitStrc;
int UNITS_GetDistanceToOtherUnit(D2UnitStrc*, D2UnitStrc*);   // 0x00000001402818C0
static __forceinline int Call_UNITS_GetDistanceToOtherUnit(UNIT* a0, UNIT* a1) { return (int)UNITS_GetDistanceToOtherUnit((D2UnitStrc*)a0, (D2UnitStrc*)a1); }
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* a0) { return (D2SeedStrc*)dbg_1409F4D40::UNITS_GetSeed((dbg_1409F4D40::UNIT*)a0); }
static __forceinline int UnitIsDead(UNIT* a0) { return dbg_1409F67C0::UnitIsDead((dbg_1409F67C0::UNIT*)a0); }
struct D2UnitStrc;
static __forceinline int Ask_sub_000000014023C6E0(D2UnitStrc* a0, D2UnitStrc* a1, int a2, int* a3) { return (int)::Known_14023C6E0::Call(a0, a1, a2, a3); }
static __forceinline int Call_sub_000000014023C6E0(UNIT* a0, UNIT* a1, int a2, int* a3) { return (int)Ask_sub_000000014023C6E0((D2UnitStrc*)a0, (D2UnitStrc*)a1, a2, (int*)a3); }
struct D2UnitStrc;
struct D2GameStrc;
static __forceinline D2UnitStrc* Ask_sub_000000014032BC80(D2GameStrc* a0, int a1, int a2) { return (D2UnitStrc*)::Known_14032BC80::Call(a0, a1, a2); }
static __forceinline void* Call_sub_000000014032BC80(Object_140C9ED20* a0, int a1, int a2) { return (void*)Ask_sub_000000014032BC80((D2GameStrc*)a0, a1, a2); }
static __forceinline void* sub_0000000140CC5540(UNIT* a0) { return (void*)dbg_140CC5540::sub_0000000140CC5540((dbg_140CC5540::UNIT*)a0); }
struct D2UnitStrc;
static __forceinline void Ask_sub_00000001402EEED0(void* a0, D2UnitStrc* a1) { ::Known_1402EEED0::Call(a0, a1); }
static __forceinline void Call_sub_00000001402EEED0(void* a0, UNIT* a1) { Ask_sub_00000001402EEED0((void*)a0, (D2UnitStrc*)a1); }
static __forceinline int sub_0000000140CC8380(D2GameStrc* a0, UNIT* a1, UNIT* a2, unsigned short a3) { return dbg_140CC8380::sub_0000000140CC8380((dbg_140CC8380::D2GameStrc*)a0, (dbg_140CC8380::UNIT*)a1, (dbg_140CC8380::UNIT*)a2, (unsigned short)a3); }
static __forceinline void sub_0000000140CC9740(D2GameStrc* a0, UNIT* a1, int a2, UNIT* a3) { dbg_140CC9740::sub_0000000140CC9740((dbg_140CC9740::D2GameStrc*)a0, (dbg_140CC9740::UNIT*)a1, a2, (dbg_140CC9740::UNIT*)a3); }
struct D2GameStrc;
struct D2UnitStrc;
static __forceinline void Ask_sub_00000001403D47E0(D2GameStrc* a0, D2UnitStrc* a1, int a2) { ::Known_1403D47E0::Call(a0, a1, a2); }
static __forceinline void Call_sub_00000001403D47E0(D2GameStrc* a0, UNIT* a1, int a2) { Ask_sub_00000001403D47E0((D2GameStrc*)a0, (D2UnitStrc*)a1, a2); }

// 0x0000000140461240
void sub_0000000140461240(Object_140C9ED20* pArg1, UNIT* pArg2, Object_140ED8FD0* pArg3)
{
    int nLocal1 = pArg3->n20;
    int nLocal2 = pArg3->n24;
    UNIT* pLocal3 = pArg3->p10;
    D2SeedStrc* pLocal4 = UNITS_GetSeed(pArg2);
    Object_140ED8FD0_1* pLocal5 = pArg3->p28;
    unsigned char nLocal6 = pArg3->n38;
    int nLocal7 = 0;
    Object_140ED8FD0_2* pLocal8 = (Object_140ED8FD0_2*)sub_0000000140CC5540(pArg2);
    if (pLocal8)
    {
        if (pLocal8->n10 == 1 && pLocal8->n1C > pArg1->n170)
        {
            UNIT* pLocal9 = (UNIT*)Call_sub_000000014032BC80(pArg1, pLocal8->n14, pLocal8->n18);
            if (!pLocal9 || UnitIsDead(pLocal9))
                Call_sub_00000001402EEED0(pArg1, pArg2);
            else
            {
                nLocal7 = 1;
                if (pLocal3 != pLocal9)
                {
                    pLocal3 = pLocal9;
                    nLocal1 = Call_UNITS_GetDistanceToOtherUnit(pArg2, pLocal3);
                    nLocal2 = Call_sub_000000014023C6E0(pArg2, pLocal3, 0, nullptr);
                }
            }
        }
        else
            Call_sub_00000001402EEED0(pArg1, pArg2);
    }
    if (nLocal2 != 0)
    {
        if (nLocal7 != 0 || sub_0000000140491090(pLocal4, 100) < pLocal5->an90[(unsigned long long)(unsigned int)nLocal6])
        {
            if (sub_0000000140491090(pLocal4, 100) < pLocal5->an96[(unsigned long long)(unsigned int)nLocal6])
            {
                sub_0000000140CC9740((D2GameStrc*)pArg1, pArg2, 5, pLocal3);
                return;
            }
            else
            {
                sub_0000000140CC9740((D2GameStrc*)pArg1, pArg2, 4, pLocal3);
                return;
            }
        }
        Call_sub_00000001403D47E0((D2GameStrc*)pArg1, pArg2, pLocal5->an96[(unsigned long long)(unsigned int)nLocal6]);
        return;
    }
    if (nLocal7 != 0 || sub_0000000140491090(pLocal4, 100) < pLocal5->an9C[(unsigned long long)(unsigned int)nLocal6])
    {
        sub_0000000140CC8380((D2GameStrc*)pArg1, pArg2, pLocal3, 0);
        return;
    }
    Call_sub_00000001403D47E0((D2GameStrc*)pArg1, pArg2, pLocal5->anA2[(unsigned long long)(unsigned int)nLocal6]);
}
