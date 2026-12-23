#include <cstring>

struct Room_140335190;
struct Unit_140335190;

extern const int g_0000000141647B20[];   // 0x0000000141647B20

struct FreeUnits_140335190
{
    char aUnknown0000[0xBB80];
    Unit_140335190* pFirst;                     // 0xBB80
    FreeUnits_140335190* pNextBlock;            // 0xBB88
};

struct UnitLists_140335190
{
    void* pUnknown0000;                         // 0x0000
    Unit_140335190* aHash[5][64];               // 0x0008
    Unit_140335190* aTail[5][64];               // 0x0A08
    Unit_140335190* aWithoutId[5];              // 0x1408
    Unit_140335190* pIterator;                  // 0x1430
    FreeUnits_140335190* pFree;                 // 0x1438
};

struct Game_140335190
{
    char aUnknown000[0x188];
    UnitLists_140335190* pUnitLists;            // 0x188
};

struct Room_140335190
{
    int nListType;                              // 0x000
    char aUnknown004[4];
    int nUnknown08;                             // 0x008
    char aUnknown00C[0x148 - 0x00C];
    Unit_140335190* pFirstUnit;                 // 0x148
};

struct Unit_140335190
{
    unsigned short wUnknown00;                  // 0x00
    unsigned short wFlags;                      // 0x02
    int nUnitId;                                // 0x04
    Room_140335190* pRoom;                      // 0x08
    unsigned int nUnknown10;                    // 0x10
    int nListType;                              // 0x14
    void* p18;                                  // 0x18
    void* p20;                                  // 0x20
    Unit_140335190* pListNext;                  // 0x28
    Unit_140335190* pListPrev;                  // 0x30
    Unit_140335190* pRoomNext;                  // 0x38
    Unit_140335190* pRoomPrev;                  // 0x40
    void* p48;                                  // 0x48
};

void sub_00000001407D0100();   // 0x00000001407D0100
struct Allocator_140335190
{
    virtual void Slot00();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
extern char g_0000000141D0B100[];   // 0x0000000141D0B100

// Takes a unit from the game's free list (adding a new block of 0x258 units from the game heap when every block is
// used up), clears it and links it at the head of the room's unit list.
// 0x0000000140335190
Unit_140335190* sub_0000000140335190(Game_140335190* pGame, Room_140335190* pRoom)
{
    UnitLists_140335190* pLists = pGame->pUnitLists;
    FreeUnits_140335190* pBlock;
    for (pBlock = pLists->pFree; pBlock; pBlock = pBlock->pNextBlock)
    {
        if (pBlock->pFirst)
            break;
    }
    if (!pBlock)
    {
        sub_00000001407D0100();
        pBlock = (FreeUnits_140335190*)reinterpret_cast<Allocator_140335190*>(g_0000000141D0B100)->Alloc(sizeof(FreeUnits_140335190), 0x10);
        memset(pBlock, 0, sizeof(FreeUnits_140335190));
        Unit_140335190* pUnit = (Unit_140335190*)pBlock;
        pBlock->pFirst = pUnit;
        for (int i = 0; i < 0x257; ++i, ++pUnit)
            pUnit->pListNext = pUnit + 1;
        pUnit->pListNext = nullptr;
        pBlock->pNextBlock = pLists->pFree->pNextBlock;
        pLists->pFree->pNextBlock = pBlock;
    }
    Unit_140335190* pUnit = pBlock->pFirst;
    pBlock->pFirst = pUnit->pListNext;
    *(unsigned long long*)pUnit = 0;
    pUnit->nUnknown10 = 0;
    pUnit->nListType = 0;
    pUnit->p18 = nullptr;
    pUnit->p20 = nullptr;
    pUnit->pListNext = nullptr;
    pUnit->pListPrev = nullptr;
    pUnit->pRoomNext = nullptr;
    pUnit->pRoomPrev = nullptr;
    pUnit->p48 = nullptr;
    pUnit->pRoom = pRoom;
    if (!pRoom)
    {
        pUnit->nListType = 6;
        pUnit->nUnknown10 = 0xFFFFFFFF;
    }
    else
    {
        Unit_140335190* pFirst = pRoom->pFirstUnit;
        pUnit->pRoomNext = pFirst;
        if (pFirst)
            pFirst->pRoomPrev = pUnit;
        pUnit->pRoomPrev = nullptr;
        pRoom->pFirstUnit = pUnit;
        pUnit->nListType = pRoom->nListType;
        pUnit->nUnknown10 = pRoom->nUnknown08;
    }
    pUnit->wFlags &= ~2;
    return pUnit;
}
