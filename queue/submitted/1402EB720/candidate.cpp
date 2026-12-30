#include <cstring>

struct Unit_1402EB720;
struct Event_1402EB720;

extern const int g_0000000141571CB8[];   // 0x0000000141571CB8

struct FreeEvents_1402EB720
{
    char aUnknown0000[0xBB80];
    Event_1402EB720* pFirst;                     // 0xBB80
    FreeEvents_1402EB720* pNextBlock;            // 0xBB88
};

struct EventLists_1402EB720
{
    void* pUnknown0000;                         // 0x0000
    Event_1402EB720* aHash[5][64];               // 0x0008
    Event_1402EB720* aTail[5][64];               // 0x0A08
    Event_1402EB720* aWithoutId[5];              // 0x1408
    Event_1402EB720* pIterator;                  // 0x1430
    FreeEvents_1402EB720* pFree;                 // 0x1438
};

struct Game_1402EB720
{
    char aUnknown000[0x188];
    EventLists_1402EB720* pEventLists;            // 0x188
};

struct Unit_1402EB720
{
    int nListType;                              // 0x000
    char aUnknown004[4];
    int nUnitId;                             // 0x008
    char aUnknown00C[0x148 - 0x00C];
    Event_1402EB720* pFirstEvent;                 // 0x148
};

struct Event_1402EB720
{
    unsigned short wUnknown00;                  // 0x00
    unsigned short wFlags;                      // 0x02
    int n04;                                // 0x04
    Unit_1402EB720* pUnit;                      // 0x08
    int nUnitId;                    // 0x10
    int nListType;                              // 0x14
    void* p18;                                  // 0x18
    void* p20;                                  // 0x20
    Event_1402EB720* pListNext;                  // 0x28
    Event_1402EB720* pListPrev;                  // 0x30
    Event_1402EB720* pUnitNext;                  // 0x38
    Event_1402EB720* pUnitPrev;                  // 0x40
    void* p48;                                  // 0x48
};

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

static __forceinline FreeEvents_1402EB720* AllocateBlock()
{
    sub_000000014075F1C0();
    FreeEvents_1402EB720* pBlock = (FreeEvents_1402EB720*)reinterpret_cast<IAllocator_415AEB00*>(&allocator)->Allocate(sizeof(FreeEvents_1402EB720), 0x10);
    memset(pBlock, 0, sizeof(FreeEvents_1402EB720));
    Event_1402EB720* pEvent = (Event_1402EB720*)pBlock;
    pBlock->pFirst = pEvent;
    for (int i = 0; i < 0x257; ++i)
    {
        pEvent->pListNext = pEvent + 1;
        pEvent = pEvent + 1;
    }
    pEvent->pListNext = nullptr;
    return pBlock;
}
static __forceinline Event_1402EB720* TakeFree(EventLists_1402EB720* pLists)
{
    FreeEvents_1402EB720* pBlock = pLists->pFree;
    while (pBlock)
    {
        if (pBlock->pFirst)
            break;
        pBlock = pBlock->pNextBlock;
    }
    if (!pBlock)
    {
        pBlock = AllocateBlock();
        pBlock->pNextBlock = pLists->pFree->pNextBlock;
        pLists->pFree->pNextBlock = pBlock;
    }
    Event_1402EB720* pEvent = pBlock->pFirst;
    pBlock->pFirst = pEvent->pListNext;
    memset(pEvent, 0, sizeof(*pEvent));
    return pEvent;
}
static __forceinline Event_1402EB720* GetFirst(Unit_1402EB720* p) { return !p ? nullptr : p->pFirstEvent; }
static __forceinline void SetFirst(Unit_1402EB720* p, Event_1402EB720* pEvent) { if (p) p->pFirstEvent = pEvent; }
static __forceinline int GetType(Unit_1402EB720* p) { if (!p) return 6; return p->nListType; }
static __forceinline unsigned int GetId(Unit_1402EB720* p) { if (!p) return -1; return p->nUnitId; }

// Takes an event from the game's free list (adding a new block of 0x258 events from the game heap when every block is
// used up), clears it and links it at the head of the unit's own list.
// 0x00000001402EB720
Event_1402EB720* sub_00000001402EB720(Game_1402EB720* pGame, Unit_1402EB720* pUnit)
{
    Event_1402EB720* pEvent = TakeFree(pGame->pEventLists);
    pEvent->pUnit = pUnit;
    pEvent->pUnitNext = GetFirst(pUnit);
    if (pEvent->pUnitNext)
        pEvent->pUnitNext->pUnitPrev = pEvent;
    pEvent->pUnitPrev = nullptr;
    SetFirst(pUnit, pEvent);
    pEvent->nListType = GetType(pUnit);
    pEvent->nUnitId = GetId(pUnit);
    pEvent->wFlags &= ~2;
    return pEvent;
}
