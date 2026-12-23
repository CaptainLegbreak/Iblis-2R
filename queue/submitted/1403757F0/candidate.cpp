#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char unk0x0000[0x3630];
    D2UnitStrc* pSpecialList;               // 0x3630
};
struct D2MemoryNodeStrc
{
    char unk0x00[0x8];
    D2MemoryNodeStrc* pNext;                // 0x08
};
struct D2MessageNodeStrc
{
    char unk0x00[0x30];
    D2MessageNodeStrc* pNext;               // 0x30
};
struct D2MemoryListStrc
{
    D2MemoryNodeStrc* pFirst;               // 0x00
};
struct Path_1400CD990;
struct Inventory;
struct Obj_140284F60;
struct InventoryPtr_14037AD50
{
    Obj_140284F60* pObject;                 // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    void* pData;                            // 0x010
    char unk0x18[0x20];
    void* path;                             // 0x038
    char unk0x40[0x50];
    InventoryPtr_14037AD50 tInventory;      // 0x090
    char unk0x98[0x28];
    D2MemoryNodeStrc* pQuestEvents;         // 0x0C0
    char unk0xC8[0x8];
    D2MemoryListStrc* pTimerList;           // 0x0D0
    char unk0xD8[0x8];
    D2MessageNodeStrc* pMessages;           // 0x0E0
    char unk0xE8[0x10];
    void* pTimer;                           // 0x0F8
    char unk0x100[0x58];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x5D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Record_14025BCE0
{
    char unk0x00[0x147];
    unsigned char hasInventory;             // 0x147
};
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* apfn[4];
    void (*Free)(IAllocator_415AEB00*, void*);   // 0x20
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
// Non-original explicit vtable view preserves dispatch through the live global object.
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct Unit;
struct Game;
struct Game_14041B130;
struct Game_140335020;
struct Room_140335020;
struct Unit_14045B500;
struct Object_000000014026C740;
struct Object_14026B870;
struct D2Object1402D7620Strc;
struct Obj_1403BB6B0;
void sub_000000014026C740(Object_000000014026C740* pObject);   // 0x000000014026C740
void sub_00000001402AA400(D2UnitStrc* pUnit);   // 0x00000001402AA400
D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x0000000140377260
void sub_0000000140436930(Game* pGame, D2UnitStrc* pUnit);   // 0x0000000140436930
void sub_000000014030FE10(D2GameStrc*, D2UnitStrc*);   // 0x000000014030FE10
void sub_000000014037DF20(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014037DF20
void sub_000000014030E3D0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014030E3D0
void sub_000000014026B870(Object_14026B870* pThis);   // 0x000000014026B870
void sub_00000001404369E0(D2GameStrc* pGame, Unit_14045B500* pUnit);   // 0x00000001404369E0
void sub_00000001403AAC60(Game*, Unit*);   // 0x00000001403AAC60
void sub_00000001403352F0(Game_140335020* pGame, Room_140335020* pRoom);   // 0x00000001403352F0
void sub_00000001402D7620(D2Object1402D7620Strc* pObject);   // 0x00000001402D7620
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
void sub_0000000140392C20(Game_14041B130*, Inventory*);   // 0x0000000140392C20
void sub_0000000140284FD0(Inventory* self);   // 0x0000000140284FD0
void sub_000000014026DF10(Unit* pUnit);   // 0x000000014026DF10
void sub_00000001403BB6B0(Obj_1403BB6B0* pThis);   // 0x00000001403BB6B0
struct Object_140227350;
void sub_000000014027E2A0(Object_140227350* pObject);   // 0x000000014027E2A0

inline Unit* AsUnit(D2UnitStrc* pUnit) { return reinterpret_cast<Unit*>(pUnit); }
inline void D2_FREE(void* pMemory)
{
    sub_00000001407D0100();
    allocator.pVtbl->Free(&allocator, pMemory);
}
inline void UNITS_SetDynamicPath(D2UnitStrc* pUnit, void* pPath)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    pUnit->path = pPath;
}
__forceinline void UNITS_FreeDynamicPath(D2UnitStrc* pUnit)
{
    if (pUnit->path)
    {
        sub_000000014026B870(static_cast<Object_14026B870*>(pUnit->path));
        UNITS_SetDynamicPath(pUnit, nullptr);
    }
}
__forceinline void UNITS_FreeStaticPath(D2UnitStrc* pUnit)
{
    if (pUnit->path)
        D2_FREE(pUnit->path);
}
inline void SUNIT_RemoveFromUnitList(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2UnitStrc** ppList;
    if (pUnit->dwUnitType == 5)
        ppList = &pGame->pSpecialList;
    else
        ppList = sub_0000000140377260(pUnit->dwUnitType, pGame, pUnit->id);
    D2UnitStrc* pPrevious = nullptr;
    D2UnitStrc* i = *ppList;
    while (i && i != pUnit)
    {
        pPrevious = i;
        i = i->pListNext;
    }
    if (i)
    {
        if (!pPrevious)
            *ppList = i->pListNext;
        else
            pPrevious->pListNext = i->pListNext;
    }
}
inline void SUNIT_DetachUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        sub_000000014026C740(reinterpret_cast<Object_000000014026C740*>(pUnit));
        break;
    }
    sub_00000001402AA400(pUnit);
    SUNIT_RemoveFromUnitList(pGame, pUnit);
}
inline void QUESTS_FreeChain(D2MemoryNodeStrc* pNode)
{
    while (pNode)
    {
        D2MemoryNodeStrc* pNext = pNode->pNext;
        D2_FREE(pNode);
        pNode = pNext;
    }
}
inline void OBJECTS_FreeHoverMessage(D2UnitStrc* pUnit)
{
    if (pUnit->pTimer)
        D2_FREE(pUnit->pTimer);
}
inline void OBJECTS_FreeTimerList(D2UnitStrc* pUnit)
{
    D2MemoryListStrc* pList = pUnit->pTimerList;
    QUESTS_FreeChain(pList->pFirst);
    D2_FREE(pList);
}
inline void ITEMS_FreeSocketInventory(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    Record_14025BCE0* pItemsTxt = sub_000000014025BCE0(pUnit->nItemsTxtVersion, pUnit->dwClassId);
    if (pItemsTxt && pItemsTxt->hasInventory)
    {
        Inventory* pInventory = static_cast<Inventory*>(sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(pUnit)));
        if (pInventory)
            sub_0000000140392C20(reinterpret_cast<Game_14041B130*>(pGame), pInventory);
        Obj_140284F60* pOld = pUnit->tInventory.pObject;
        pUnit->tInventory.pObject = nullptr;
        if (pOld)
            sub_0000000140284FD0(reinterpret_cast<Inventory*>(pOld));
    }
}
inline void SUNITEVENT_FreeEvents(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_00000001403352F0(reinterpret_cast<Game_140335020*>(pGame), reinterpret_cast<Room_140335020*>(pUnit));
}
inline void D2_DELETE(void* const& pMemory)
{
    sub_00000001407D0100();
    if (pMemory)
        allocator.pVtbl->Free(&allocator, pMemory);
}
inline void SUNITMSG_FreeUnitMessages(D2UnitStrc* pUnit)
{
    D2MessageNodeStrc* pNode = pUnit->pMessages;
    while (pNode)
    {
        D2MessageNodeStrc* pNext = pNode->pNext;
        D2_FREE(pNode);
        pNode = pNext;
    }
    pUnit->pMessages = nullptr;
}

// Takes a unit out of the game: out of its room and list, then everything it owns, then the unit itself.
// 0x00000001403757F0
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2_ASSERT(pGame);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType < 6);
    SUNIT_DetachUnit(pGame, pUnit);
    if (pUnit->pQuestEvents)
    {
        QUESTS_FreeChain(pUnit->pQuestEvents);
        pUnit->pQuestEvents = nullptr;
    }
    switch (pUnit->dwUnitType)
    {
    case 0:
        sub_0000000140436930(reinterpret_cast<Game*>(pGame), pUnit);
        sub_000000014030FE10(pGame, pUnit);
        sub_000000014037DF20(pGame, pUnit);
        sub_000000014030E3D0(pGame, pUnit);
        UNITS_FreeDynamicPath(pUnit);
        break;
    case 1:
        sub_00000001404369E0(pGame, reinterpret_cast<Unit_14045B500*>(pUnit));
        UNITS_FreeDynamicPath(pUnit);
        sub_00000001403AAC60(reinterpret_cast<Game*>(pGame), AsUnit(pUnit));
        break;
    case 2:
        OBJECTS_FreeHoverMessage(pUnit);
        OBJECTS_FreeTimerList(pUnit);
        SUNITEVENT_FreeEvents(pGame, pUnit);
        UNITS_FreeStaticPath(pUnit);
        D2_DELETE(pUnit->pData);
        break;
    case 3:
        UNITS_FreeDynamicPath(pUnit);
        sub_00000001402D7620(reinterpret_cast<D2Object1402D7620Strc*>(pUnit));
        SUNITEVENT_FreeEvents(pGame, pUnit);
        break;
    case 4:
        ITEMS_FreeSocketInventory(pGame, pUnit);
        SUNITEVENT_FreeEvents(pGame, pUnit);
        sub_000000014026DF10(AsUnit(pUnit));
        UNITS_FreeStaticPath(pUnit);
        break;
    case 5:
        UNITS_FreeStaticPath(pUnit);
        break;
    }
    SUNITMSG_FreeUnitMessages(pUnit);
    sub_00000001403BB6B0(reinterpret_cast<Obj_1403BB6B0*>(pUnit));
    sub_000000014027E2A0(reinterpret_cast<Object_140227350*>(pUnit));
}
