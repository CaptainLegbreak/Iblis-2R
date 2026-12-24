// Iblis-Codex: MONSTERREGION_SpawnMonsterGroup (Source/D2Game/Unknown_0054DAC0.cpp).
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                      // 0x00
    unsigned int nHighSeed;                     // 0x04
};
struct D2GameStrc
{
    char aPad000[0x106];
    unsigned char nVersion;                 // 0x106
};
struct Path
{
    unsigned short nOffsetX;                // 0x00
    unsigned short x;                       // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short y;                       // 0x06
    char aPad08[8];
    int staticX;                           // 0x10
    int staticY;                           // 0x14
};
struct D2UnitStrc
{
    int nType;                              // 0x000
    char aPad004[0x24];
    D2SeedStrc tSeed;                       // 0x028
    char aPad030[8];
    Path* pPath;                            // 0x038
};
struct Linked_14006CB50
{
    char aPad00[6];
    unsigned char nFlags06;                 // 0x06
};
struct D2DataTablesStrc
{
    char aPad000[0xF98];
    int nMonStats;                          // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct SpawnArgs_140430680
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int n2C;                                // 0x2C
    unsigned short n30;                     // 0x30
    unsigned short wUnknown;                // 0x32
    unsigned int dwUnknown;                 // 0x34
    void* p38;                              // 0x38
};
int sub_000000014035FAB0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pTile, int nMonsterId, int* pX, int* pY, int nFlags);   // 0x000000014035FAB0
void* Spawn(SpawnArgs_140430680* pArgs);   // 0x000000014042FF30
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
void* sub_00000001403767C0(int nType, int nClassId, int nX, int nY, void* pGame, void* pRoom, short nAllocFlags, int nMode, int nArg9, void* pArg10);   // 0x00000001403767C0
void* sub_0000000140430750(void* pGame, void* pCoordList, D2UnitStrc* pUnit, int nId, int nUnused, int nValue, unsigned short wFlags);   // 0x0000000140430750

inline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline short MONSTERS_ValidateId(unsigned char nVersion, int nId)
{
    if (nId < 0 || nId >= GetDataTables(nVersion)->nMonStats)
        return -1;
    return static_cast<short>(nId);
}
inline int MONSTERS_CheckFlag(unsigned char nVersion, int nId, int nFlag)
{
    Linked_14006CB50* const pRecord = sub_000000014006CB50(nVersion, nId);
    if (!pRecord)
        return false;
    const int nFlags = pRecord->nFlags06;
    return nFlags & nFlag;
}
inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->nType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->staticX;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->x;
        return 0;
    }
}
inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->nType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->staticY;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->y;
        return 0;
    }
}
inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nNext = static_cast<unsigned long long>(pSeed->nLowSeed) * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nNext);
    pSeed->nHighSeed = static_cast<unsigned int>(nNext >> 32);
    return static_cast<unsigned int>(nNext);
}
inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (nMax & (nMax - 1))
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// Spawns a monster in the room and nMin to nMax monsters in all around it.
// 0x000000014035FEE0
D2UnitStrc* sub_000000014035FEE0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pCoordList, int nMonsterId, unsigned char nMin, unsigned char nMax)
{
    if (!nMin || !nMax || nMax < nMin)
        return nullptr;

    int nX;
    int nY;
    if (!sub_000000014035FAB0(pGame, pRoom, pCoordList, nMonsterId, &nX, &nY, 1))
        return nullptr;

    SpawnArgs_140430680 tArgs;
    tArgs.n20 = 0;
    tArgs.n30 = 0x10;
    tArgs.nX = nX;
    tArgs.n1C = 1;
    tArgs.nY = nY;
    tArgs.p38 = nullptr;
    tArgs.n18 = nMonsterId;
    tArgs.pRoom = pRoom;
    tArgs.n2C = -1;
    tArgs.pGame = pGame;
    tArgs.p10 = pCoordList;
    D2UnitStrc* const pMonster = static_cast<D2UnitStrc*>(Spawn(&tArgs));
    if (!pMonster)
        return nullptr;

    --nMin;
    --nMax;
    if (MONSTERS_CheckFlag(pGame->nVersion, nMonsterId, 4) && 0x210 == MONSTERS_ValidateId(pGame->nVersion, nMonsterId))
        sub_00000001403767C0(2, 0x232, CLIENTS_GetUnitX(pMonster), CLIENTS_GetUnitY(pMonster), pGame, pRoom, 1, 0, 0, nullptr);

    for (int nCount = nMin + SEED_RollLimitedRandomNumber(&pMonster->tSeed, nMax - nMin + 1); nCount > 0; --nCount)
        sub_0000000140430750(pGame, pCoordList, pMonster, nMonsterId, 0, 3, 0x10);
    return pMonster;
}
