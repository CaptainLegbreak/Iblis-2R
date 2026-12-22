#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;      // 0x00
    unsigned int nHighSeed;     // 0x04
};
inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}
inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

struct Game
{
    char pad0000[0x21D0];
    D2SeedStrc* pSeed;                      // 0x21D0
};
struct Level_14036E4E0
{
    char pad000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct RoomEx_14036E4E0
{
    char pad00[0x90];
    Level_14036E4E0* pLevel;                // 0x90
};
struct Room_14036E4E0
{
    char pad00[0x18];
    RoomEx_14036E4E0* pRoomEx;              // 0x18
};
struct UnitData_14036E4E0
{
    char pad00[8];
    unsigned char nState;                   // 0x08
};
struct Unit
{
    int type;                               // 0x00
    char aUnk04[0x10 - 0x04];
    UnitData_14036E4E0* pUnitData;          // 0x10
    char aUnk18[0xC8 - 0x18];
    bool bInit;                             // 0xC8
    char aUnkC9[0x124 - 0xC9];
    unsigned int flags;                     // 0x124
};
Unit* sub_000000014036E280(Game* pGame, Room_14036E4E0* pRoom, int nClassId, int nX, int nY, int nFlags);   // 0x000000014036E280
void UNITS_ChangeAnimMode(Unit*, int);   // 0x000000014027F320

// Spawns an object in a room (in level 25 always class 0x173). In levels 62-64 only half of them start ready; a
// level-25 one must be an object and gets state 3. Every spawned unit is flagged 0x80 and set to mode 0.
// 0x000000014036E4E0
Unit* sub_000000014036E4E0(Game* pGame, Room_14036E4E0* pRoom, int nClassId, int nX, int nY, int nFlags)
{
    int nLevelId;
    if (!pRoom)
        nLevelId = 0;
    else
        nLevelId = pRoom->pRoomEx->pLevel->nLevelId;
    Unit* pUnit = sub_000000014036E280(pGame, pRoom, nLevelId != 25 ? nClassId : 0x173, nX, nY, nFlags);
    if (pUnit)
    {
        if ((unsigned int)(nLevelId - 0x3E) > 2 || SEED_RollLimitedRandomNumber(pGame->pSeed, 100) <= 50)
        {
            pUnit->bInit = true;
            if (nLevelId == 25)
            {
                D2_ASSERT(pUnit->type == 2);
                pUnit->pUnitData->nState = 3;
            }
        }
        pUnit->flags |= 0x80;
        UNITS_ChangeAnimMode(pUnit, 0);
    }
    return pUnit;
}
