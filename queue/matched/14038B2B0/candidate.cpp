#include "D2Assert.h"

struct Data_14038B2B0
{
    char aUnk00[0x34];
    int nEnabled;                    // 0x34
};

struct Entry_14038B2B0
{
    int nType;                       // 0x00
    char aUnk04[0x34];
    Data_14038B2B0* pData;           // 0x38
};

struct Event_14038B2B0
{
    char aUnk00[8];
    Entry_14038B2B0* pEntry;         // 0x08
};

struct Game;
struct Unit;
void sub_000000014032D230(Game* pGame, Unit* pUnit, int nMode);   // 0x000000014032D230

// Handles an event for an entry that must exist and must not be of type 5: when the entry's data is enabled it is
// processed in mode 2 and the event counts as handled.
// 0x000000014038B2B0
int sub_000000014038B2B0(Game* pGame, Event_14038B2B0* pEvent)
{
    Entry_14038B2B0* pEntry = pEvent->pEntry;
    D2_ASSERT(pEntry);
    D2_ASSERT(pEntry->nType != 5);
    if (!pEntry->pData->nEnabled)
        return 0;
    sub_000000014032D230(pGame, reinterpret_cast<Unit*>(pEntry), 2);
    return 1;
}
