#include "D2Assert.h"

struct Data_1403E3710
{
    char aUnk00[0x34];
    int nEnabled;                    // 0x34
};

struct Entry_1403E3710
{
    int nType;                       // 0x00
    char aUnk04[0x34];
    Data_1403E3710* pData;           // 0x38
};

struct Event_1403E3710
{
    char aUnk00[8];
    Entry_1403E3710* pEntry;         // 0x08
};

struct Game;
struct Unit;
void sub_0000000140378920(Game* pGame, Unit* pUnit, int nMode);   // 0x0000000140378920

// Handles an event for an entry that must exist and must not be of type 5: when the entry's data is enabled it is
// processed in mode 2 and the event counts as handled.
// 0x00000001403E3710
int sub_00000001403E3710(Game* pGame, Event_1403E3710* pEvent)
{
    Entry_1403E3710* pEntry = pEvent->pEntry;
    D2_ASSERT(pEntry);
    D2_ASSERT(pEntry->nType != 5);
    if (!pEntry->pData->nEnabled)
        return 0;
    sub_0000000140378920(pGame, reinterpret_cast<Unit*>(pEntry), 2);
    return 1;
}
