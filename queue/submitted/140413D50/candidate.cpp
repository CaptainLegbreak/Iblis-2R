// Iblis-Codex: AIUTIL_CanSelectHostileTarget (Source/D2Game/Ai/AiUtil.cpp).
// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                      // 0x00
    unsigned int nHighSeed;                     // 0x04
};
struct D2StatListExStrc
{
    char aPad000[0x1C];
    int dwFlags;                             // 0x01C
    char aPad020[0xB10];
    unsigned int adwStates[16];             // 0xB30
};
struct Unit
{
    int nType;                              // 0x000
    char aPad004[8];
    int mode;                              // 0x00C
    char aPad010[0x18];
    D2SeedStrc pSeed;                       // 0x028
    char aPad030[0x58];
    D2StatListExStrc* stats;          // 0x088
    char aPad090[0x94];
    unsigned int flags;                   // 0x124
    unsigned int secondaryFlags;                 // 0x128
    char aPad12C[0x91];
    unsigned char nVersion;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char aPad000[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct D2DrlgLevelStrc
{
    char aPad000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char aPad000[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char aPad000[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_0000000140283680(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int flags, int* pExtra);   // 0x0000000140283680
int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bUnk);   // 0x0000000140379B10

inline D2UnitStrc* Cast(Unit* pUnit) { return reinterpret_cast<D2UnitStrc*>(pUnit); }
inline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline bool SUNIT_IsDead(Unit* pUnit)
{
    if (pUnit->flags & 0x10000)
        return true;
    switch (pUnit->nType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}
inline bool DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return false;
    switch (pRoom->data->pLevel->nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    default:
        return false;
    }
}
inline bool STATES_CheckState(Unit* pUnit, int nState)
{
    switch (pUnit->nType)
    {
    case 0:
    case 1:
    case 3:
        if (nState < GetDataTables(pUnit->nVersion)->nStates)
        {
            D2StatListExStrc* const stats = pUnit->stats;
            return stats && stats->dwFlags < 0 && (stats->adwStates[static_cast<unsigned int>(nState) >> 5] & (1u << (nState & 31))) != 0;
        }
        break;
    }
    return false;
}
inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, unsigned int nMax)
{
    const unsigned long long nNext = static_cast<unsigned long long>(pSeed->nLowSeed) * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nNext);
    pSeed->nHighSeed = static_cast<unsigned int>(nNext >> 32);
    return static_cast<unsigned int>(nNext) % nMax;
}

__forceinline bool UNITS_CanFight(Unit* pUnit)
{
    switch (pUnit->nType)
    {
    case 0:
    case 1:
        return true;
    default:
        return false;
    }
}

// May the unit pick this hostile player or monster as its target?
// 0x0000000140413D50
int sub_0000000140413D50(D2GameStrc* pGame, Unit* pUnit, Unit* pTarget)
{
    if (!pUnit || !UNITS_CanFight(pUnit) || !pTarget || !UNITS_CanFight(pTarget) || SUNIT_IsDead(pTarget) || SUNIT_IsDead(pUnit))
        return 0;
    if (DUNGEON_IsRoomInTown(UNITS_GetRoom(Cast(pTarget))) || !(pTarget->flags & 4))
        return 0;

    if (STATES_CheckState(pTarget, 146))
    {
        switch (pTarget->nType)
        {
        case 0:
            if (static_cast<int>(SEED_RollLimitedRandomNumber(&pTarget->pSeed, 100)) < 80 && !sub_0000000140283680(Cast(pUnit), Cast(pTarget), 0, nullptr))
                return 0;
            break;
        case 1:
            if (sub_0000000140283680(Cast(pUnit), Cast(pTarget), 0, nullptr))
                return 0;
            break;
        }
    }
    return sub_0000000140379B10(pGame, Cast(pUnit), Cast(pTarget), true);
}
