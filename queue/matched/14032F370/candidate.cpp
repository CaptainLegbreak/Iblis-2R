#include "D2Assert.h"

struct Level_140320790 { char pad00[0x1f8]; int id; };
struct RoomEx_140320790 { char pad00[0x90]; Level_140320790* level; };
struct D2ActiveRoomStrc { char pad00[0x18]; RoomEx_140320790* roomEx; };

struct Unit_14032F370;
struct Path_14032F370
{
    char pad00[0x28];
    Unit_14032F370* pTargetUnit;            // 0x28
};
struct Unit_14032F370
{
    int dwUnitType;                         // 0x00
    char pad04[0x34];
    Path_14032F370* pPath;                  // 0x38
    char pad40[0x70];
    Unit_14032F370* pListNext;              // 0xB0
};
struct Act_14032F370
{
    char pad00[0x18];
    Unit_14032F370* pFirstUnit;             // 0x18
};
struct Game_14032F370
{
    char pad00[0x106];
    unsigned char nVersion;                 // 0x106
    char pad107[0x89];
    Act_14032F370** ppAct;                  // 0x190
};

D2ActiveRoomStrc* UNITS_GetRoom(Unit_14032F370* pUnit);   // 0x0000000140237CA0
// iblis: differs same unit object as D2UnitStrc; local view with the path and list link
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x0000000140212520

static inline Unit_14032F370* GetListNext_14032F370(Unit_14032F370* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pListNext;
}

// Returns the unit's path target while it is still among the units of the act the unit stands in; otherwise clears
// the target and returns null.
// 0x000000014032F370
Unit_14032F370* sub_000000014032F370(Game_14032F370* pGame, Unit_14032F370* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    Path_14032F370* pPath = pUnit->pPath;
    Unit_14032F370* pTarget = pPath->pTargetUnit;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (pRoom)
    {
        int nLevel = pRoom->roomEx->level->id;
        if (nLevel)
        {
            unsigned char nAct = DATATBLS_GetActFromLevel(pGame->nVersion, nLevel);
            Act_14032F370* pAct = pGame->ppAct[nAct];
            D2_ASSERT(pAct);
            for (Unit_14032F370* p = pAct->pFirstUnit; p; p = GetListNext_14032F370(p))
            {
                if (p == pTarget)
                    return pTarget;
            }
        }
    }
    pPath->pTargetUnit = nullptr;
    return nullptr;
}
