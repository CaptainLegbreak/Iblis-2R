struct Room_140335020;
struct Unit_140335020;

extern const int g_0000000141647B20[];   // 0x0000000141647B20

struct FreeUnits_140335020
{
    char aUnknown0000[0xBB80];
    Unit_140335020* pFirst;                     // 0xBB80
};

struct UnitLists_140335020
{
    void* pUnknown0000;                         // 0x0000
    Unit_140335020* aHash[5][64];               // 0x0008
    Unit_140335020* aTail[5][64];               // 0x0A08
    Unit_140335020* aWithoutId[5];              // 0x1408
    Unit_140335020* pIterator;                  // 0x1430
    FreeUnits_140335020* pFree;                 // 0x1438
};

struct Game_140335020
{
    char aUnknown000[0x188];
    UnitLists_140335020* pUnitLists;            // 0x188
};

struct Room_140335020
{
    char aUnknown000[0x148];
    Unit_140335020* pFirstUnit;                 // 0x148
};

struct Unit_140335020
{
    unsigned short wUnknown00;                  // 0x00
    unsigned short wFlags;                      // 0x02
    int nUnitId;                                // 0x04
    Room_140335020* pRoom;                      // 0x08
    char aUnknown10[4];                         // 0x10
    int nListType;                              // 0x14
    char aUnknown18[0x10];                      // 0x18
    Unit_140335020* pListNext;                  // 0x28
    Unit_140335020* pListPrev;                  // 0x30
    Unit_140335020* pRoomNext;                  // 0x38
    Unit_140335020* pRoomPrev;                  // 0x40
};

inline Unit_140335020** GetListHead_140335020(Game_140335020* pGame, Unit_140335020* pUnit)
{
    int nList = g_0000000141647B20[pUnit->nListType];
    if (pUnit->nUnitId == -1)
        return &pGame->pUnitLists->aWithoutId[nList];
    return &pGame->pUnitLists->aHash[nList][pUnit->nUnitId % 64];
}

inline Unit_140335020** GetListTail_140335020(Game_140335020* pGame, Unit_140335020* pUnit)
{
    if (pUnit->nUnitId == -1)
        return 0;
    return &pGame->pUnitLists->aTail[g_0000000141647B20[pUnit->nListType]][pUnit->nUnitId % 64];
}

// Takes a unit out of the game's lists and its room's unit list and puts it on the free list; a unit that is
// still in use is only marked for removal.
namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140335020
__declspec(noinline) void sub_0000000140335020(Game_140335020* pGame, Unit_140335020* pUnit)
{
    UnitLists_140335020* pLists = pGame->pUnitLists;
    if (pUnit->wFlags & 1)
    {
        pUnit->wFlags |= 8;
        return;
    }

    if (pUnit == pLists->pIterator)
        pLists->pIterator = pUnit->pListNext;

    if (pUnit->pListPrev)
        pUnit->pListPrev->pListNext = pUnit->pListNext;
    else
        *GetListHead_140335020(pGame, pUnit) = pUnit->pListNext;

    if (pUnit->pListNext)
    {
        pUnit->pListNext->pListPrev = pUnit->pListPrev;
    }
    else
    {
        Unit_140335020** ppTail = GetListTail_140335020(pGame, pUnit);
        if (ppTail && *ppTail == pUnit)
            *ppTail = pUnit->pListPrev;
    }

    if (pUnit->pRoom)
    {
        if (pUnit->pRoomNext)
            pUnit->pRoomNext->pRoomPrev = pUnit->pRoomPrev;
        if (pUnit->pRoomPrev)
            pUnit->pRoomPrev->pRoomNext = pUnit->pRoomNext;
        else if (pUnit->pRoom)
            pUnit->pRoom->pFirstUnit = pUnit->pRoomNext;
    }

    FreeUnits_140335020* pFree = pLists->pFree;
    pUnit->pListNext = pFree->pFirst;
    pUnit->pListPrev = 0;
    pFree->pFirst = pUnit;
    pUnit->wFlags = 2;
}
}

// Frees every unit in the room and clears each one's room pointer.
// 0x00000001403352F0
void sub_00000001403352F0(Game_140335020* pGame, Room_140335020* pRoom)
{
    if (pRoom)
    {
        for (Unit_140335020* pUnit = pRoom->pFirstUnit; pUnit;)
        {
            Unit_140335020* pNext = pUnit->pRoomNext;
            sub_0000000140335020(pGame, pUnit);
            pUnit->pRoom = 0;
            pUnit = pNext;
        }
        pRoom->pFirstUnit = 0;
    }
}
