// Counts one more object spawn in a room's level and asks for a spawn when the room can take one: never in towns, in
// rooms flagged as special or in levels beyond the table. Returns 1 when it may go on.
#include "D2Assert.h"

struct Holder_14023D330;
struct ObjectRegion_140374100;

struct D2DrlgLevelStrc
{
    char _unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomDataStrc
{
    char _unk0x00[0xA8];
    unsigned int dwFlags;                   // 0xA8
};

struct D2RoomExStrc
{
    char _unk0x00[0x40];
    D2DrlgRoomDataStrc* pRoomData;          // 0x40
    char _unk0x48[0x50 - 0x48];
    unsigned int dwFlags;                   // 0x50
    char _unk0x54[0x74 - 0x54];
    int nType;                              // 0x74
    char _unk0x78[0x90 - 0x78];
    D2DrlgLevelStrc* pLevel;                // 0x90
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    D2RoomExStrc* pRoomEx;                  // 0x18
};

struct LevelSpawns_140374310
{
    unsigned char nKind;                    // 0x00
    char _unk0x01[3];
    int nSpawned;                           // 0x04
    int nMax;                               // 0x08
};

struct D2ObjectControlStrc
{
    char _unk0x00[0x68];
    LevelSpawns_140374310* pLevels[1];      // 0x68
};

struct D2GameStrc
{
    char _unk0x0000[0x106];
    unsigned char nVersion;                 // 0x106
    char _unk0x0107[0x190 - 0x107];
    Holder_14023D330** ppHolders;           // 0x190
    char _unk0x0198[0x21D0 - 0x198];
    D2ObjectControlStrc* pObjectControl;    // 0x21D0
};

struct Settings_140374310
{
    char _unk0x000[0x180];
    int nFlags;                             // 0x180
};

struct D2DataTablesStrc
{
    char _unk0x0000[0x1488];
    int nLevelsRecords;                     // 0x1488
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

int sub_000000014023D330(unsigned char nVersion, Holder_14023D330* pHolder, int nId);   // 0x000000014023D330
// iblis: differs the first argument is the data version here
int sub_0000000140374100(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, LevelSpawns_140374310* pRegion, int nFlags);   // 0x0000000140374100
// iblis: differs the result is only tested against 1 here

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int DUNGEON_IsTownLevelId(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return 1;
    default:
        return 0;
    }
}

// 0x0000000140374310
int sub_0000000140374310(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, Settings_140374310* pSettings)
{
    D2_ASSERT(pRoom);
    D2RoomExStrc* pRoomEx = pRoom->pRoomEx;
    D2_ASSERT(pRoomEx);

    const unsigned int dwFlags = pRoomEx->dwFlags;
    if (dwFlags & 0x30000)
        return 0;
    if ((dwFlags >> 23) & 1)
        return 0;

    const int nLevelId = pRoomEx->pLevel->nLevelId;
    LevelSpawns_140374310* pSpawns = pGame->pObjectControl->pLevels[nLevelId];
    if (!nLevelId)
        return 0;
    if (pRoomEx->nType == 1)
    {
        const unsigned int dwRoomFlags = pRoomEx->pRoomData->dwFlags & 0x80;
        if (dwRoomFlags)
            return 0;
    }
    if (nLevelId >= DATATBLS_GetDataTables(pGame->nVersion)->nLevelsRecords)
        return 0;
    if (DUNGEON_IsTownLevelId(pRoomEx->pLevel->nLevelId))
        return 0;

    if (pSpawns->nMax == 0x7FFFFFFF)
        pSpawns->nMax = sub_000000014023D330(pGame->nVersion, pGame->ppHolders[pSpawns->nKind], nLevelId);
    ++pSpawns->nSpawned;

    if (pSettings->nFlags && sub_0000000140374100(pGame, pRoom, pSpawns, pSettings->nFlags) == 1)
        return 0;
    return 1;
}
