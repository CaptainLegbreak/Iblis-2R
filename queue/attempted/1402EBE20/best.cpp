struct Room_1402EB5B0;
struct Game;
struct UnitEvent;
typedef void (*EventFn)(Game* pGame, Room_1402EB5B0* pUnit, unsigned int nType, int nArg, int nArg2);
typedef void (*EventDefault)(Game* pGame, Room_1402EB5B0* pUnit);

struct UnitLists_1402EB5B0
{
    char aUnknown0000[0x1430];
    UnitEvent* pIterator;                  // 0x1430
};
struct Game
{
    char aUnknown000[0x170];
    int nFrame;                             // 0x170
};
struct UnitEvent
{
    unsigned short nType : 8; unsigned short nRest : 8;
    unsigned short wFlags;                      // 0x02
    int nUnitId;                                // 0x04
    Room_1402EB5B0* pRoom;                      // 0x08
    char aUnknown10[8];                         // 0x10
    int nArg;                                   // 0x18
    int nArg2;                                  // 0x1C
    char aUnknown20[8];                         // 0x20
    UnitEvent* pListNext;                  // 0x28
    char aUnknown30[0x18];                      // 0x30
    EventFn pfnHandler;                         // 0x48
};
extern EventDefault const g_0000000141646480[];   // 0x0000000141646480
void sub_00000001402EB5B0(Game* pGame, UnitEvent* pUnit);   // 0x00000001402EB5B0

inline unsigned char GetType_1402EBE20(const UnitEvent* p) { return p->nType; }
static inline void Run_1402EBE20(Game* pGame, UnitEvent* pEvent)
{
    pEvent->wFlags |= 1;
    if (pEvent->pfnHandler)
        pEvent->pfnHandler(pGame, pEvent->pRoom, pEvent->nType, pEvent->nArg, pEvent->nArg2);
    else
        g_0000000141646480[*(unsigned char*)pEvent](pGame, pEvent->pRoom);
    pEvent->wFlags &= ~1;
}

// Runs a list of timed events: with bAtFrame only those due at the game's frame, each of which is then taken out; else all of them,
// and only those marked for removal are taken out.
// 0x00000001402EBE20
void sub_00000001402EBE20(Game* pGame, UnitLists_1402EB5B0* pLists, UnitEvent* pEvent, int bAtFrame)
{
    pLists->pIterator = nullptr;
    if (bAtFrame)
    {
        while (pEvent)
        {
            pLists->pIterator = pEvent->pListNext;
            if (pEvent->nUnitId == pGame->nFrame)
            {
                Run_1402EBE20(pGame, pEvent);
                sub_00000001402EB5B0(pGame, pEvent);
            }
            pEvent = pLists->pIterator;
        }
    }
    else
    {
        while (pEvent)
        {
            pLists->pIterator = pEvent->pListNext;
            Run_1402EBE20(pGame, pEvent);
            if (pEvent->wFlags & 8)
                sub_00000001402EB5B0(pGame, pEvent);
            pEvent = pLists->pIterator;
        }
    }
}
