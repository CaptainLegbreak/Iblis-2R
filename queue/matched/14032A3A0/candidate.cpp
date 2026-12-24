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
struct Path_1400B6400;
struct Inventory;
struct Obj_14023DF70;
struct InventoryPtr_14032F660
{
    Obj_14023DF70* pObject;                 // 0x00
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
    InventoryPtr_14032F660 tInventory;      // 0x090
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
struct Record_140214DE0
{
    char unk0x00[0x147];
    unsigned char hasInventory;             // 0x147
};
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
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
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Unit;
struct Game;
struct Game_1403C2B40;
struct Game_1402EB5B0;
struct Room_1402EB5B0;
struct Unit_14040FD30;
struct Object_00000001402258C0;
struct Object_1402249F0;
struct D2Object14028F940Strc;
struct Obj_14036F980;
void sub_00000001402258C0(Object_00000001402258C0* pObject);   // 0x00000001402258C0
void sub_0000000140262690(D2UnitStrc* pUnit);   // 0x0000000140262690
D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x000000014032BC10
void sub_00000001403EACA0(Game* pGame, D2UnitStrc* pUnit);   // 0x00000001403EACA0
void sub_00000001402C6DA0(D2GameStrc*, D2UnitStrc*);   // 0x00000001402C6DA0
void sub_0000000140332860(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140332860
void sub_00000001402C5320(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001402C5320
void sub_00000001402249F0(Object_1402249F0* pThis);   // 0x00000001402249F0
void sub_00000001403EAD50(D2GameStrc* pGame, Unit_14040FD30* pUnit);   // 0x00000001403EAD50
void sub_000000014035EEC0(Game*, Unit*);   // 0x000000014035EEC0
void sub_00000001402EB880(Game_1402EB5B0* pGame, Room_1402EB5B0* pRoom);   // 0x00000001402EB880
void sub_000000014028F940(D2Object14028F940Strc* pObject);   // 0x000000014028F940
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
void sub_00000001403479A0(Game_1403C2B40*, Inventory*);   // 0x00000001403479A0
void sub_000000014023DFE0(Inventory* self);   // 0x000000014023DFE0
void sub_0000000140226FD0(Unit* pUnit);   // 0x0000000140226FD0
void sub_000000014036F980(Obj_14036F980* pThis);   // 0x000000014036F980
struct Object_140227350;
void sub_0000000140237350(Object_140227350* pObject);   // 0x0000000140237350

inline Unit* AsUnit(D2UnitStrc* pUnit) { return reinterpret_cast<Unit*>(pUnit); }
inline void D2_FREE(void* pMemory)
{
    sub_000000014075F1C0();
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
        sub_00000001402249F0(static_cast<Object_1402249F0*>(pUnit->path));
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
        ppList = sub_000000014032BC10(pUnit->dwUnitType, pGame, pUnit->id);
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
        sub_00000001402258C0(reinterpret_cast<Object_00000001402258C0*>(pUnit));
        break;
    }
    sub_0000000140262690(pUnit);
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
    Record_140214DE0* pItemsTxt = sub_0000000140214DE0(pUnit->nItemsTxtVersion, pUnit->dwClassId);
    if (pItemsTxt && pItemsTxt->hasInventory)
    {
        Inventory* pInventory = static_cast<Inventory*>(sub_0000000140236970(reinterpret_cast<Unit_140236970*>(pUnit)));
        if (pInventory)
            sub_00000001403479A0(reinterpret_cast<Game_1403C2B40*>(pGame), pInventory);
        Obj_14023DF70* pOld = pUnit->tInventory.pObject;
        pUnit->tInventory.pObject = nullptr;
        if (pOld)
            sub_000000014023DFE0(reinterpret_cast<Inventory*>(pOld));
    }
}
inline void SUNITEVENT_FreeEvents(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_00000001402EB880(reinterpret_cast<Game_1402EB5B0*>(pGame), reinterpret_cast<Room_1402EB5B0*>(pUnit));
}
inline void D2_DELETE(void* const& pMemory)
{
    sub_000000014075F1C0();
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
// 0x000000014032A3A0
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
        sub_00000001403EACA0(reinterpret_cast<Game*>(pGame), pUnit);
        sub_00000001402C6DA0(pGame, pUnit);
        sub_0000000140332860(pGame, pUnit);
        sub_00000001402C5320(pGame, pUnit);
        UNITS_FreeDynamicPath(pUnit);
        break;
    case 1:
        sub_00000001403EAD50(pGame, reinterpret_cast<Unit_14040FD30*>(pUnit));
        UNITS_FreeDynamicPath(pUnit);
        sub_000000014035EEC0(reinterpret_cast<Game*>(pGame), AsUnit(pUnit));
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
        sub_000000014028F940(reinterpret_cast<D2Object14028F940Strc*>(pUnit));
        SUNITEVENT_FreeEvents(pGame, pUnit);
        break;
    case 4:
        ITEMS_FreeSocketInventory(pGame, pUnit);
        SUNITEVENT_FreeEvents(pGame, pUnit);
        sub_0000000140226FD0(AsUnit(pUnit));
        UNITS_FreeStaticPath(pUnit);
        break;
    case 5:
        UNITS_FreeStaticPath(pUnit);
        break;
    }
    SUNITMSG_FreeUnitMessages(pUnit);
    sub_000000014036F980(reinterpret_cast<Obj_14036F980*>(pUnit));
    sub_0000000140237350(reinterpret_cast<Object_140227350*>(pUnit));
}
