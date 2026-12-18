// 0x000000014013AAA0  D2Client\src\Game\RosterPets.cpp
// D2R-only (pets). Asks for the unit's roster entry to be refreshed (request 8, 0x1401BD970) on behalf of the local
// player; a unit without a roster entry needs nothing.
#include "D2Assert.h"

struct D2UnitStrc;

struct RosterPetEntry
{
    char _unk0x00[0x0C];
    int nRosterId;                                     // +0x0C
};

int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
RosterPetEntry* sub_000000014013B270_FindEntry(int nUnitId);   // 0x000000014013B270
int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
int sub_00000001401BD970_Request(int nRosterId, int nPlayerId, int nRequest);   // 0x00000001401BD970

// 0x000000014013AAA0
int sub_000000014013AAA0_RequestRefresh(D2UnitStrc* pUnit)
{
#line 610 "D2Client\\src\\Game\\RosterPets.cpp"
    RosterPetEntry* pEntry = sub_000000014013B270_FindEntry(UNITS_GetUnitId(pUnit, __FILE__, __LINE__));
    const int nRosterId = pEntry ? pEntry->nRosterId : -1;
#line 611 "D2Client\\src\\Game\\RosterPets.cpp"
    const int nPlayerId = UNITS_GetUnitId(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()), __FILE__, __LINE__);
#line 613 "D2Client\\src\\Game\\RosterPets.cpp"
    D2_ASSERT(nPlayerId != -1);
    if (nRosterId != -1)
    {
        return sub_00000001401BD970_Request(nRosterId, nPlayerId, 8);
    }
    return 1;
}
