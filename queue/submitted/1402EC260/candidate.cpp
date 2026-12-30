// Adds an event to the game's list for the unit's type and fills in its arguments.
struct Unit;
struct Event_1402EC260
{
    unsigned char nEventType;               // 0x00
    unsigned short wFlags;                  // 0x02
    int n04;                                // 0x04
    char aUnknown08[0x18 - 0x08];
    unsigned int aArgs[3];
    Event_1402EC260* pNext;                 // 0x28
    Event_1402EC260* pPrev;                 // 0x30
    char aUnknown38[0x48 - 0x38];
    void* pCallback;                        // 0x48
};
struct EventLists_1402EC260
{
    char aUnknown0000[0x1408];
    Event_1402EC260* apLists[8];            // 0x1408
};
struct D2GameStrc_1402EC260
{
    char aUnknown000[0x188];
    EventLists_1402EC260* pEventLists;      // 0x188
};
struct D2UnitStrc_1402EC260
{
    int dwUnitType;                         // 0x00
};
extern const int g_0000000141571CB8[];   // 0x0000000141571CB8
Event_1402EC260* sub_00000001402EB720(D2GameStrc_1402EC260* pGame, D2UnitStrc_1402EC260* pUnit);   // 0x00000001402EB720

inline int GetUnitType(D2UnitStrc_1402EC260* pUnit)
{
    int nType = 6; if (pUnit) nType = pUnit->dwUnitType; return nType;
}

static __forceinline Event_1402EC260** EVENT_GetList(D2GameStrc_1402EC260* pGame, int nType) { return &pGame->pEventLists->apLists[g_0000000141571CB8[nType]]; }
static __forceinline void EVENT_Link(Event_1402EC260** ppList, Event_1402EC260* pEvent)
{
    Event_1402EC260* pHead = *ppList;
    pEvent->pNext = pHead;
    pEvent->pPrev = nullptr; if (pHead) pHead->pPrev = pEvent;
    *ppList = pEvent;
}
// 0x00000001402EC260
void sub_00000001402EC260(D2GameStrc_1402EC260* pGame, D2UnitStrc_1402EC260* pUnit, int nEventType, int nUnused, int nArg1, int nArg2, int nArg3)
{
    if (nEventType >= 15)
        return;
    void* const pCallback = nullptr;   // non-original: the callers' callback argument is always null, and the link put 0 in its place
    Event_1402EC260* pEvent = sub_00000001402EB720(pGame, pUnit);
    pEvent->nEventType = (unsigned char)nEventType;
    pEvent->n04 = -1;
    pEvent->wFlags |= 4;
    pEvent->aArgs[0] = nArg1;
    pEvent->aArgs[1] = nArg2;
    pEvent->aArgs[2] = nArg3;
    pEvent->pCallback = pCallback;
    EVENT_Link(EVENT_GetList(pGame, GetUnitType(pUnit)), pEvent);
}
