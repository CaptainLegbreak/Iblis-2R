#include "D2Assert.h"

struct HeapInit_14075F1C0;
struct IAllocator_415AEB00;
struct D2ActiveRoomStrc;

struct Allocator_1402C1F10
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);              // 0x20
};
struct D2ItemDataStrc
{
    char unk0x00[0x30];
    int nExpireFrame;                       // 0x30: the frame at which a dropped item goes away
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char unk0x00C[0x10 - 0x0C];
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x124 - 0x18];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x160 - 0x128];
    D2UnitStrc* pRoomNext;                   // 0x160: the room's next unit
};
struct Room_1402C1F10
{
    char unk0x00[0xA8];
    D2UnitStrc* pUnitFirst;                 // 0xA8
    Room_1402C1F10* pRoomNext;              // 0xB0
};
struct Act_1402C1F10
{
    char unk0x00[0x18];
    Room_1402C1F10* pRoom;                  // 0x18
};
struct D2InactiveItemNodeStrc
{
    D2InactiveItemNodeStrc* pNext;          // 0x00
    int nFrame;                             // 0x08: the frame at which the item goes away
};
struct D2InactiveUnitListStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    D2InactiveItemNodeStrc* pInactiveItems; // 0x08
    char unk0x10[0x10];
    D2InactiveUnitListStrc* pNext;          // 0x20
};
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemFormat;              // 0x106
    char unk0x107[0x170 - 0x107];
    int dwGameFrame;                        // 0x170
    char unk0x174[0x190 - 0x174];
    Act_1402C1F10** actII;                  // 0x190
    char unk0x198[0x1B0 - 0x198];
    D2InactiveUnitListStrc** pInactiveUnitList;     // 0x1B0
};
struct D2DataTablesStrc
{
    char unk0x000[0x108];
    int actCount;                           // 0x108
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_00000001401F79B0(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x00000001401F79B0
void sub_0000000140237A30(D2UnitStrc* pUnit);   // 0x0000000140237A30
void sub_0000000140262690(D2UnitStrc* pUnit);   // 0x0000000140262690
void sub_00000001402E4020(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x00000001402E4020

inline void FOG_Free(void* pMemory)
{
    sub_000000014075F1C0();
    reinterpret_cast<Allocator_1402C1F10*>((char*)&allocator)->Free(pMemory);
}

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Takes an item off the ground and frees it.
inline void RemoveItem_1402C1F10(D2GameStrc* pGame, D2UnitStrc* pItem)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pItem);
    if (pRoom)
    {
        sub_00000001401F79B0(pRoom, pItem->dwUnitType, pItem->dwUnitId);
        sub_0000000140237A30(pItem);
        sub_0000000140262690(pItem);
    }
    pItem->dwFlagEx &= ~2u;
    sub_00000001402E4020(pGame, pItem);
}

inline void RemoveOldItems_1402C1F10(D2GameStrc* pGame, int nAct)
{
    Act_1402C1F10* pAct = pGame->actII[nAct];
    if (!pAct)
        return;
    const int nFrame = pGame->dwGameFrame;
    for (Room_1402C1F10* pRoom = pAct->pRoom; pRoom; pRoom = pRoom->pRoomNext)
    {
        D2UnitStrc* pNext = pRoom->pUnitFirst;
        while (pNext)
        {
            D2UnitStrc* pUnit = pNext;
            pNext = pUnit->pRoomNext;
            if (pUnit->dwUnitType != 4)
                continue;
            D2ItemDataStrc* pItemData = pUnit->pItemData;
            if (pItemData->nExpireFrame && pItemData->nExpireFrame <= nFrame)
                RemoveItem_1402C1F10(pGame, pUnit);
        }
    }
}

inline int KeepsItem_1402C1F10(D2GameStrc* pGame, D2InactiveItemNodeStrc* pItem)
{
    if (!pItem->nFrame)
        return 1;
    if (pGame->dwGameFrame > pItem->nFrame)
        return 0;
    return 1;
}

inline void RemoveOldInactiveItems_1402C1F10(D2GameStrc* pGame, int nAct)
{
    for (D2InactiveUnitListStrc* pList = pGame->pInactiveUnitList[nAct]; pList; pList = pList->pNext)
    {
        D2InactiveItemNodeStrc* pPrevious = nullptr;
        D2InactiveItemNodeStrc* pItem = pList->pInactiveItems;
        while (pItem)
        {
            D2InactiveItemNodeStrc* pNext = pItem->pNext;
            if (!KeepsItem_1402C1F10(pGame, pItem))
            {
                if (pPrevious)
                    pPrevious->pNext = pNext;
                else
                    pList->pInactiveItems = pNext;
                FOG_Free(pItem);
            }
            else
            {
                pPrevious = pItem;
            }
            pItem = pNext;
        }
    }
}

// Every 1500 frames, removes the items on the ground of every act whose time is over.
// 0x00000001402C1F10
void sub_00000001402C1F10(D2GameStrc* pGame)
{
    if (pGame->dwGameFrame % 1500)
        return;
    for (int i = 0; i < DATATBLS_GetDataTables(pGame->nItemFormat)->actCount; ++i)
    {
        RemoveOldItems_1402C1F10(pGame, i);
        RemoveOldInactiveItems_1402C1F10(pGame, i);
    }
}
