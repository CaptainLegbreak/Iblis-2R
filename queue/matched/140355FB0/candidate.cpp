#include "D2Assert.h"
#include <emmintrin.h>
#include <cstring>

struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};
struct ItemPosition;
ItemPosition* sub_000000014028A520(ItemPosition* pPosition);   // 0x000000014028A520
// iblis: differs the same object under the type this unit uses
// One place an item can be: on the ground, in a grid, on the body or on the cursor.
struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C

    // On the cursor.
    ItemPosition()
    {
        sub_000000014028A520(this);
    }
    ItemPosition(int nItemMode, int nItemPage, D2PathPointStrc tItemPoint, int nItemLoc)
    {
        nMode = nItemMode;
        nPage = nItemPage;
        tPoint = tItemPoint;
        nBodyLoc = nItemLoc;
    }
    ItemPosition(int nItemMode, int nItemPage, unsigned short nX, unsigned short nY, int nItemLoc)
    {
        nMode = nItemMode;
        nPage = nItemPage;
        tPoint.X = nX;
        tPoint.Y = nY;
        nBodyLoc = nItemLoc;
    }

    bool operator==(const ItemPosition& tOther) const
    {
        return nMode == tOther.nMode && nBodyLoc == tOther.nBodyLoc && nPage == tOther.nPage && tPoint.X == tOther.tPoint.X
            && tPoint.Y == tOther.tPoint.Y;
    }
};
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x40];
    unsigned char nPrevPage;                // 0x5C
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x01C
    char unk0x20[0xB10];
    unsigned int aStates[8];                // 0xB30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int nUnitId;                            // 0x008
    int mode;                               // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x70];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x94];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x5D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nVersion;                 // 0x0106
    char unk0x0107[0x2129];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

bool sub_0000000140321300(D2UnitStrc* pPlayer, ItemPosition* pFrom, ItemPosition* pTo, int* pItemIds, size_t nItems);   // 0x0000000140321300
// iblis: differs the same object under the type this unit uses
void sub_00000001403923A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x00000001403923A0

int sub_000000014033C780(void* pUnused, D2UnitStrc* pActor, D2UnitStrc* pTarget, int nMode, bool bFlag);   // 0x000000014033C780

struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct Record_14025BCE0
{
    char unk0x000[0x12C];
    unsigned char b12C;                     // 0x12C
};
struct Inventory
{
    unsigned int signature;                 // 0x00
    char unk0x04[0x3C];
    void* cursor;                      // 0x40
};
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0

int sub_000000014026FAC0(D2UnitStrc* pItem);   // 0x000000014026FAC0
D2PathPointStrc sub_000000014027E790(D2UnitStrc* pUnit);   // 0x000000014027E790

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* aSlots[4];
    void (*Free)(IAllocator_415AEB00* pAllocator, void* pMemory);   // 0x20
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array
{
    unsigned short* data;                   // 0x00
    unsigned long long size;                // 0x08
    unsigned long long capacity : 63;       // 0x10
    unsigned long long notOwned : 1;
};
void sub_000000014024BD10(Array* pArray, unsigned long long nRequired);   // 0x000000014024BD10
int sub_0000000140288020(Inventory* pInventory, D2UnitStrc* pItem, unsigned short* pSlot, Array* pTaken);   // 0x0000000140288020

// An array that keeps its first 16 values in itself.
struct SlotArray : Array
{
    unsigned short aInline[16];             // 0x18

    SlotArray()
    {
        size = 0;
        data = aInline;
        capacity = 16;
        notOwned = 1;
    }
    ~SlotArray()
    {
        if (!notOwned)
        {
            unsigned short* pOld = data;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pOld);
        }
    }

    // The value may be one of the array's own.
    void PushBack(const unsigned short& nValue)
    {
        const unsigned long long nIndex = &nValue - data;
        if (size == capacity)
            sub_000000014024BD10(this, capacity + 1);
        unsigned short* pNew = data + size;
        if (nIndex < size)
            *pNew = data[nIndex];
        else
            *pNew = nValue;
        ++size;
    }
};

// Its body in view (non-original): the link knew that it leaves r8 and r9 alone.
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x0000000140377260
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

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, const int& nUnitIdRef)
{
    D2_ASSERT(pGame);
    const int nUnitId = nUnitIdRef;
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->nUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

// non-original: the id through a vector register (no code comes of it), so that it is read behind the test of the game.
__forceinline int Keep(int nValue)
{
    return _mm_cvtsi128_si32(_mm_cvtsi32_si128(nValue));
}

// The same for the second search.
inline D2UnitStrc* SUNIT_GetServerUnitV(D2GameStrc* pGame, int nUnitType, const int& nUnitIdRef)
{
    D2_ASSERT(pGame);
    const int nUnitId = Keep(nUnitIdRef);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->nUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        if (bSet)
            pItem->pItemData->dwItemFlags |= dwFlag;
        else
            pItem->pItemData->dwItemFlags &= ~dwFlag;
    }
}

inline void ITEMS_SetPrevPage(D2UnitStrc* pItem, unsigned char nPage)
{
    D2ItemDataStrc* pItemData = pItem && pItem->dwUnitType == 4 ? pItem->pItemData : nullptr;
    if (pItemData)
        pItemData->nPrevPage = nPage;
}

inline void UNITS_SetUpdateFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->secondaryFlags |= nFlag;
}

inline void SUNIT_SetUpdate(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        UNITS_SetUpdateFlag(pUnit, 1);
        if (pUnit->dwUnitType == 0)
            UNITS_SetUpdateFlag(pUnit, 2);
    }
}

inline void SUNIT_MoveItem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, const ItemPosition& tTo)
{
    sub_00000001403923A0(pGame, pUnit, pItem, nArg4, nArg5, tTo.nMode, tTo.nPage, tTo.nBodyLoc, tTo.tPoint);
}

inline int GetType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline D2StatListStrc* GetExtended(D2UnitStrc* pUnit)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return nullptr;
    if (pStatList->nFlags >= 0)
        return nullptr;
    return pStatList;
}

inline int CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (GetType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState >= GetTables(pUnit->tableIndex)->nStates)
        return 0;
    D2StatListStrc* pStatList = GetExtended(pUnit);
    if (!pStatList)
        return 0;
    const unsigned int nBits = pStatList->aStates[nState >> 5] & (1u << (nState & 31));
    return nBits != 0;
}

inline void* INVENTORY_GetCursorItem(Inventory* pInventory)
{
    if (pInventory && pInventory->signature == 0x1020304)
        return pInventory->cursor;
    return nullptr;
}

inline bool IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return true;
    if (pUnit->dwFlags & 0x10000)
        return true;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

inline bool ITEMS_IsBeltable(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
        return false;
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord->b12C != 0;
}

#pragma pack(push, 1)
struct ItemPlace_140355FB0
{
    int nItemId;                            // 0x00
    unsigned char nSquare;                  // 0x04
    unsigned char nSlot;                    // 0x05
};
struct Packet_140355FB0
{
    unsigned char nId;                      // 0x00
    unsigned char nCount;                   // 0x01
    ItemPlace_140355FB0 aItems[16];         // 0x02
};
#pragma pack(pop)

// non-original: keeps the test in an int of its own, which settles the registers of the loop.
inline int Hold(bool bFlag)
{
    int nValue = bFlag;
    int& nHeld = nValue;
    return nHeld;
}

struct SlotOut
{
    unsigned short nValue;
    unsigned short nPad;
};

struct ItemIds_140355FB0
{
    int aIds[16];
};

// Client packet: moves up to 16 items from the backpack to the belt.
// 0x0000000140355FB0
int sub_0000000140355FB0(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_140355FB0* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_140355FB0));
    // non-original: Keep makes the compiler treat the copy as unaligned; the original has it aligned.
    alignas(16) Packet_140355FB0 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    if (INVENTORY_GetCursorItem((Inventory*)sub_000000014027D6D0(pPlayer)))
        return 1;
    if (CheckState(pPlayer, 54) || IsDead(pPlayer))
        return 1;

    ItemIds_140355FB0 tItemIds;
    ItemPosition aFrom[16];
    ItemPosition aTo[16];
    if ((unsigned long long)tPacket.nCount - 1 > 15)
        return 1;
    Inventory* pInventory = (Inventory*)sub_000000014027D6D0(pPlayer);
    SlotArray tTaken;
    for (int i = 0; i < (unsigned long long)tPacket.nCount; ++i)
    {
        D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, tPacket.aItems[i].nItemId);
        if (!pItem || !sub_000000014026FAC0(pItem) || Hold(!ITEMS_IsBeltable(pItem)))
            return 1;
        aFrom[i] = ItemPosition(0, 0, sub_000000014027E790(pItem), 0);
        if (!(aFrom[i] == ItemPosition(0, 0, tPacket.aItems[i].nSquare & 0xF, tPacket.aItems[i].nSquare >> 4, 0)))
            return 1;
        aTo[i] = ItemPosition(2, 0xFF, tPacket.aItems[i].nSlot, 0, 0);
        SlotOut tSlot;
        if (!sub_0000000140288020(pInventory, pItem, &tSlot.nValue, &tTaken))
            return 1;
        if (!(ItemPosition(2, 0xFF, tSlot.nValue, 0, 0) == aTo[i]))
            return 1;
        tItemIds.aIds[i] = pItem->nUnitId;
        tTaken.PushBack((unsigned short)(int)aTo[i].tPoint.X);
    }
    if (!sub_0000000140321300(pPlayer, aFrom, aTo, tItemIds.aIds, tPacket.nCount))
        return 1;

    for (int i = 0; i < (unsigned long long)tPacket.nCount; ++i)
    {
        D2UnitStrc* pItem = SUNIT_GetServerUnitV(pGame, 4, tItemIds.aIds[i]);
        ITEMS_SetPrevPage(pItem, (unsigned char)aFrom[i].nPage);
        // non-original: an empty loop that leaves no code; it settles the registers of this loop.
        for (int nOnce = 1; nOnce; --nOnce) {}
        sub_00000001403923A0(pGame, pPlayer, pItem, 0x20, 4, aFrom[i].nMode, aFrom[i].nPage, aFrom[i].nBodyLoc, aFrom[i].tPoint);
        ITEMS_SetPrevPage(pItem, 0);
        sub_00000001403923A0(pGame, pPlayer, pItem, 0, 0x400, aTo[i].nMode, aTo[i].nPage, aTo[i].nBodyLoc, aTo[i].tPoint);
    }
    return 0;
}
