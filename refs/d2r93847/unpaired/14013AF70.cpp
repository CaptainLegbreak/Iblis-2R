// 0x000000014013AF70  D2Client\src\Game\RosterPets.cpp
// D2R-only (pets). For one owner's pets in the client's roster of monster class 0x16B or 0x16C, refreshes their
// alignment against the local player (0x1401BD970 with 8; an owner the roster lacks counts as hostile), as
// 0x14013B0C0 does for class-4 pets; the first setter runs only while 0x14009A530 and 0x14009A550 agree.
#include "D2Assert.h"

struct D2UnitStrc;

struct RosterPet
{
    short nMonClass;                                   // +0x00
    char _unk0x02[0x08 - 0x02];
    int nPetId;                                        // +0x08
    int nOwnerId;                                      // +0x0C
    char _unk0x10[0x30 - 0x10];
    RosterPet* pNext;                                  // +0x30
};

extern RosterPet* gpRosterPets;   // 0x0000000142A4DC10

int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0
int sub_000000014009A530(D2UnitStrc* pUnit);   // 0x000000014009A530
int sub_000000014009A550(D2UnitStrc* pUnit);   // 0x000000014009A550
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
RosterPet* sub_000000014013B270_FindEntry(int nPetId);   // 0x000000014013B270
int sub_00000001401BD970(int nUnitId, int nOtherId, int nFlags);   // 0x00000001401BD970
void sub_000000014009B5F0(D2UnitStrc* pUnit, int bFriendly);   // 0x000000014009B5F0
void sub_000000014009B5C0(D2UnitStrc* pUnit, int bFriendly);   // 0x000000014009B5C0

// 0x000000014013AF70
void sub_000000014013AF70_UpdateOwnerPets(int nOwnerId)
{
    for (RosterPet* pPet = gpRosterPets; pPet; pPet = pPet->pNext)
    {
        if (pPet->nOwnerId != nOwnerId)
        {
            continue;
        }

        switch (pPet->nMonClass)
        {
        case 0x16B:
        case 0x16C:
            break;
        default:
            continue;
        }

        D2UnitStrc* pUnit = sub_000000014009A5D0_FindUnit(pPet->nPetId, 1);
        if (!pUnit)
        {
            continue;
        }

        const int nMode = sub_000000014009A530(pUnit);
#line 610 "D2Client\\src\\Game\\RosterPets.cpp"
        RosterPet* pEntry = sub_000000014013B270_FindEntry(UNITS_GetUnitId(pUnit, __FILE__, __LINE__));
        const int nEntryOwnerId = pEntry ? pEntry->nOwnerId : -1;
#line 611 "D2Client\\src\\Game\\RosterPets.cpp"
        const int nLocalId = UNITS_GetUnitId(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()), __FILE__, __LINE__);
#line 613 "D2Client\\src\\Game\\RosterPets.cpp"
        D2_ASSERT(nLocalId != -1);
        const int nHostile = nEntryOwnerId != -1 ? sub_00000001401BD970(nEntryOwnerId, nLocalId, 8) : 1;
        const int bFriendly = nHostile == 0;
        if (nMode == sub_000000014009A550(pUnit))
        {
            sub_000000014009B5C0(pUnit, bFriendly);
        }
        sub_000000014009B5F0(pUnit, bFriendly);
    }
}
