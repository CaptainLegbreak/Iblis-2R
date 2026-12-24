struct Room_1402EB5B0;
struct Unit_1402EB5B0;

extern const int g_0000000141571CB8[];   // 0x0000000141571CB8

struct FreeUnits_1402EB5B0
{
    char aUnknown0000[0xBB80];
    Unit_1402EB5B0* pFirst;                     // 0xBB80
};

struct UnitLists_1402EB5B0
{
    void* pUnknown0000;                         // 0x0000
    Unit_1402EB5B0* aHash[5][64];               // 0x0008
    Unit_1402EB5B0* aTail[5][64];               // 0x0A08
    Unit_1402EB5B0* aWithoutId[5];              // 0x1408
    Unit_1402EB5B0* pIterator;                  // 0x1430
    FreeUnits_1402EB5B0* pFree;                 // 0x1438
};

struct Game_1402EB5B0
{
    char aUnknown000[0x188];
    UnitLists_1402EB5B0* pUnitLists;            // 0x188
};

struct Room_1402EB5B0
{
    char aUnknown000[0x148];
    Unit_1402EB5B0* pFirstUnit;                 // 0x148
};

struct Unit_1402EB5B0
{
    unsigned short wUnknown00;                  // 0x00
    unsigned short wFlags;                      // 0x02
    int nUnitId;                                // 0x04
    Room_1402EB5B0* pRoom;                      // 0x08
    char aUnknown10[4];                         // 0x10
    int nListType;                              // 0x14
    char aUnknown18[0x10];                      // 0x18
    Unit_1402EB5B0* pListNext;                  // 0x28
    Unit_1402EB5B0* pListPrev;                  // 0x30
    Unit_1402EB5B0* pRoomNext;                  // 0x38
    Unit_1402EB5B0* pRoomPrev;                  // 0x40
};

inline Unit_1402EB5B0** GetListHead_1402EB5B0(Game_1402EB5B0* pGame, Unit_1402EB5B0* pUnit)
{
    int nList = g_0000000141571CB8[pUnit->nListType];
    if (pUnit->nUnitId == -1)
        return &pGame->pUnitLists->aWithoutId[nList];
    return &pGame->pUnitLists->aHash[nList][pUnit->nUnitId % 64];
}

inline Unit_1402EB5B0** GetListTail_1402EB5B0(Game_1402EB5B0* pGame, Unit_1402EB5B0* pUnit)
{
    if (pUnit->nUnitId == -1)
        return 0;
    return &pGame->pUnitLists->aTail[g_0000000141571CB8[pUnit->nListType]][pUnit->nUnitId % 64];
}

// Takes a unit out of the game's lists and its room's unit list and puts it on the free list; a unit that is
// still in use is only marked for removal.
namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001402EB5B0
__declspec(noinline) void sub_00000001402EB5B0(Game_1402EB5B0* pGame, Unit_1402EB5B0* pUnit)
{
    UnitLists_1402EB5B0* pLists = pGame->pUnitLists;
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
        *GetListHead_1402EB5B0(pGame, pUnit) = pUnit->pListNext;

    if (pUnit->pListNext)
    {
        pUnit->pListNext->pListPrev = pUnit->pListPrev;
    }
    else
    {
        Unit_1402EB5B0** ppTail = GetListTail_1402EB5B0(pGame, pUnit);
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

    FreeUnits_1402EB5B0* pFree = pLists->pFree;
    pUnit->pListNext = pFree->pFirst;
    pUnit->pListPrev = 0;
    pFree->pFirst = pUnit;
    pUnit->wFlags = 2;
}
}

// Frees every unit in the room and clears each one's room pointer.
// 0x00000001402EB880
void sub_00000001402EB880(Game_1402EB5B0* pGame, Room_1402EB5B0* pRoom)
{
    if (pRoom)
    {
        for (Unit_1402EB5B0* pUnit = pRoom->pFirstUnit; pUnit;)
        {
            Unit_1402EB5B0* pNext = pUnit->pRoomNext;
            sub_00000001402EB5B0(pGame, pUnit);
            pUnit->pRoom = 0;
            pUnit = pNext;
        }
        pRoom->pFirstUnit = 0;
    }
}
