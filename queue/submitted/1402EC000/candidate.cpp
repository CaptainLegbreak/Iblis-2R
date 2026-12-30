#include "D2Assert.h"

struct Unit_1402EB720;
struct Event_1402EB720
{
    unsigned char nEventType;               // 0x00
    unsigned short wFlags;                  // 0x02
    int n04;                                // 0x04
    Unit_1402EB720* pUnit;                  // 0x08
    int nUnitId;                            // 0x10
    int nListType;                          // 0x14
    int aArgs[3];                           // 0x18
    Event_1402EB720* pNext;                 // 0x28
    Event_1402EB720* pPrev;                 // 0x30
    Event_1402EB720* pUnitNext;             // 0x38
    Event_1402EB720* pUnitPrev;             // 0x40
    void* pCallback;                        // 0x48
};
struct EventLists_1402EB720
{
    void* pUnknown0000;                     // 0x0000
    Event_1402EB720* aHash[5][64];          // 0x0008
    Event_1402EB720* aTail[5][64];          // 0x0A08
    Event_1402EB720* aWithoutId[5];         // 0x1408
};
struct Game_1402EB720
{
    char unk0x000[0x170];
    int dwGameFrame;                        // 0x170
    char unk0x174[0x188 - 0x174];
    EventLists_1402EB720* pEventLists;      // 0x188
};
struct D2StatListExStrc
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xAF0 - 0x20];
    unsigned int aStateFlags[8];            // 0xAF0
};
struct Unit_1402EB720
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    char unk0x010[0x88 - 0x10];
    D2StatListExStrc* stats;                // 0x088
    char unk0x090[0x124 - 0x90];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x1BD - 0x12C];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern const int g_0000000141571CB8[];   // 0x0000000141571CB8
void sub_00000001402EC260(Game_1402EB720* pGame, Unit_1402EB720* pUnit, int nEventType, int nUnused, int nArg1, int nArg2, int nArg3);   // 0x00000001402EC260
// iblis: differs the same game and unit under the types this function uses
Event_1402EB720* sub_00000001402EB720(Game_1402EB720* pGame, Unit_1402EB720* pUnit);   // 0x00000001402EB720
void SUNIT_SetUninterruptable(Unit_1402EB720* pUnit, int bSetUninterruptable);   // 0x000000014032EBF0
// iblis: differs the same unit under the type this function uses

__forceinline int UNITS_GetType(const Unit_1402EB720* pUnit) { if (!pUnit) return 6; return pUnit->dwUnitType; }
__forceinline bool STATES_CheckState(Unit_1402EB720* pUnit, int nState)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    const unsigned char nVersion = pUnit->nItemsTxtVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return nState < g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount && pUnit->stats && pUnit->stats->dwFlags < 0
        && (pUnit->stats->aStateFlags[nState >> 5] & (1u << (nState & 31)));
}
__forceinline bool UNITS_IsDead(Unit_1402EB720* pUnit)
{
    if (pUnit->dwFlagEx & 0x10000)
        return true;
    switch (UNITS_GetType(pUnit))
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    }
    if (pUnit->secondaryFlags & 0x4000000)
        return true;
    return false;
}
__forceinline Event_1402EB720** EVENT_GetTail(Game_1402EB720* pGame, int nUnitType, int nFrame)
{
    const int nList = g_0000000141571CB8[nUnitType];
    if (nFrame == -1)
        return nullptr;
    return &pGame->pEventLists->aTail[nList][nFrame % 64];
}
__forceinline Event_1402EB720** EVENT_GetHead(Game_1402EB720* pGame, int nUnitType, int nFrame)
{
    const int nList = g_0000000141571CB8[nUnitType];
    EventLists_1402EB720* pLists = pGame->pEventLists;
    if (nFrame == -1)
        return &pLists->aWithoutId[nList];
    return &pLists->aHash[nList][nFrame % 64];
}

// Has an event happen to a unit in a given frame; without a frame it goes to the list of those that wait for no time.
// 0x00000001402EC000
void EVENT_ScheduleTimer(Game_1402EB720* pGame, Unit_1402EB720* pUnit, int nEventType, int nFrame, void* pCallback, int nArg1, int nArg2, int nArg3)
{
    if (nEventType >= 15)
        return;
    if (nFrame == -1)
    {
        sub_00000001402EC260(pGame, pUnit, nEventType, 0 /* never read; the Debug build passes 0 */, nArg1, nArg2, nArg3);
        return;
    }
    if (nFrame <= pGame->dwGameFrame)
        nFrame = pGame->dwGameFrame + 1;
    if (UNITS_GetType(pUnit) == 1 && nEventType == 2 && STATES_CheckState(pUnit, 54))
    {
        SUNIT_SetUninterruptable(pUnit, 0);
        if (UNITS_IsDead(pUnit))
            return;
    }
    Event_1402EB720* pEvent = sub_00000001402EB720(pGame, pUnit);
    pEvent->nEventType = (unsigned char)nEventType;
    pEvent->n04 = nFrame;
    pEvent->aArgs[0] = nArg1;
    pEvent->aArgs[1] = nArg2;
    pEvent->aArgs[2] = nArg3;
    pEvent->pCallback = pCallback;
    Event_1402EB720** ppTail = EVENT_GetTail(pGame, pEvent->nListType, pEvent->n04);
    pEvent->pNext = nullptr;
    pEvent->pPrev = *ppTail;
    if (pEvent->pPrev)
        pEvent->pPrev->pNext = pEvent;
    *ppTail = pEvent;
    Event_1402EB720** ppHead = EVENT_GetHead(pGame, pEvent->nListType, pEvent->n04);
    if (!*ppHead)
        *ppHead = pEvent;
}
