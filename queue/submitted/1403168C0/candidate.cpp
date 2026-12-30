#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                    // 0x00
    unsigned int nHighSeed;                   // 0x04
};
struct D2ClientStrc;
struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x000[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x090
};
struct ClientList_1403168C0
{
    D2ClientStrc** ppData;                  // 0x00
    unsigned long long nSize;               // 0x08

    D2ClientStrc** begin() const { return ppData; }
    D2ClientStrc** end() const { return ppData + nSize; }
};
struct D2ActiveRoomStrc
{
    char unk0x000[0x18];
    D2DrlgRoomStrc* data;                   // 0x018
    char unk0x020[0x68 - 0x20];
    ClientList_1403168C0 tClients;          // 0x068
    char unk0x078[0xA0 - 0x78];
    D2SeedStrc tSeed;                       // 0x0A0
};
struct D2MonsterRegionStrc
{
    char unk0x000[0x2C4];
    int nWanderers;                         // 0x2C4: the wandering monsters spawned so far
};
struct D2GameStrc
{
    char unk0x0000[0x104];
    unsigned char nSlot;              // 0x0104
    char unk0x0105;
    unsigned char nItemsTxtVersion;         // 0x0106
    char unk0x0107[0x1D0 - 0x107];
    D2MonsterRegionStrc* apRegions[0xACA];  // 0x01D0
};
struct Record14029FB60
{
    char unk0x000[0xD];
    unsigned char nAct;                     // 0x00D
    char unk0x00E[0x24 - 0xE];
    int nUnk24[3];                          // 0x024: for each difficulty
    char unk0x030[0x36 - 0x30];
    unsigned char bWandering;               // 0x036
};
struct Wandering_1403168C0
{
    char unk0x00[0x1C];
    int nChance;                            // 0x1C: out of 100
    int nMost;                              // 0x20
    int nOneIn;                             // 0x24: a power of two
    char unk0x28[0x8C - 0x28];
};
struct D2DataTablesStrc
{
    char unk0x000[0x100];
    Wandering_1403168C0* pActs;        // 0x100
    int actCount;                         // 0x108
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
Record14029FB60* sub_0000000140257E10(unsigned char nSlot, int nId);   // 0x0000000140257E10
void sub_00000001403165B0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2MonsterRegionStrc* pRegion, Record14029FB60* pLevelRecord);   // 0x00000001403165B0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}
__forceinline D2SeedStrc* DUNGEON_GetSeedFromRoom(D2ActiveRoomStrc* pRoom)
{
    return pRoom ? &pRoom->tSeed : nullptr;
}
__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long n = (unsigned long long)pSeed->nLowSeed * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nHighSeed = *(unsigned int*)((char*)&n + 4);
    pSeed->nLowSeed = *(unsigned int*)&n;
    return pSeed->nLowSeed;
}
__forceinline unsigned int SEED_RollPowerOfTwo(D2SeedStrc* pSeed, int nMax)
{
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}
__forceinline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (nMax & (nMax - 1))
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}
__forceinline int ROOM_AreClientsValid(const D2ActiveRoomStrc* pRoom)
{
    for (D2ClientStrc* pClient : pRoom->tClients)
        D2_ASSERT(pClient);
    return true;
}
__forceinline void DUNGEON_GetClientsFromRoom(const D2ActiveRoomStrc* pRoom, D2ClientStrc*** pppClients, unsigned long long* pnClients)
{
    D2_ASSERT(pRoom);
    D2_ASSERT(ROOM_AreClientsValid(pRoom));
    *pppClients = pRoom->tClients.ppData;
    *pnClients = pRoom->tClients.nSize;
}
__forceinline Wandering_1403168C0* MONSTERPLACE_GetWandering(D2DataTablesStrc* pDataTables, unsigned char nAct)
{
    return &pDataTables->pActs[nAct];
}
__forceinline void MONSTERPLACE_TrySpawnWanderer(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nLevelId, Record14029FB60* pLevelRecord)
{
    const unsigned char nAct = pLevelRecord->nAct;
    if (nAct >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->actCount)
        return;
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(pGame->nItemsTxtVersion);
    if (SEED_RollLimitedRandomNumber(DUNGEON_GetSeedFromRoom(pRoom), 100) >= MONSTERPLACE_GetWandering(pDataTables, nAct)->nChance)
        return;
    D2MonsterRegionStrc* pRegion = pGame->apRegions[nLevelId];
    if (pRegion->nWanderers >= MONSTERPLACE_GetWandering(pDataTables, nAct)->nMost)
        return;
    sub_00000001403165B0(pGame, pRoom, pRegion, pLevelRecord);
}

// Now and then spawns wandering monsters in a room that no client is in, as far as its level still allows them.
// 0x00000001403168C0
void sub_00000001403168C0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom)
{
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    Record14029FB60* pLevelRecord = sub_0000000140257E10(pGame->nItemsTxtVersion, nLevelId);
    const unsigned char nAct = pLevelRecord->nAct;
    if (nAct >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->actCount)
        return;
    const int nOneIn = MONSTERPLACE_GetWandering(DATATBLS_GetDataTables(pGame->nItemsTxtVersion), nAct)->nOneIn;
    if (SEED_RollPowerOfTwo(DUNGEON_GetSeedFromRoom(pRoom), nOneIn))
        return;
    D2ClientStrc** ppClients;
    unsigned long long nClients;
    DUNGEON_GetClientsFromRoom(pRoom, &ppClients, &nClients);
    if (nClients)
        return;
    if (!pLevelRecord->bWandering || !pLevelRecord->nUnk24[pGame->nSlot])
        return;
    MONSTERPLACE_TrySpawnWanderer(pGame, pRoom, nLevelId, pLevelRecord);
}
