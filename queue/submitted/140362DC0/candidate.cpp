// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2PlayerPetNodeStrc
{
    unsigned int nFlags;                    // 0x00
    int nPetId;                             // 0x04
    int nValue00;                           // 0x08
    int nValue04;                           // 0x0C
    int nValue08;                           // 0x10
    int unk0x14;
    D2PlayerPetNodeStrc* pNext;             // 0x18
};
struct D2PlayerPetEntryStrc
{
    D2PlayerPetNodeStrc* pPets;             // 0x00
    int nCount;                             // 0x08
    int nMax;                               // 0x0C
    void* pGroup;                           // 0x10
    void* pNext;                            // 0x18
};
struct D2PlayerPetListStrc
{
    D2PlayerPetEntryStrc* pEntries;         // 0x00
    void* pGroups;                          // 0x08
};
struct D2PlayerDataStrc
{
    char unk0x00[0x98];
    D2PlayerPetListStrc* pPetList;          // 0x98
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2DataTablesStrc
{
    char unk0x00[0x1300];
    int nPetTypeCount;                      // 0x1300
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

void sub_0000000140362700(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2PlayerPetEntryStrc* pEntry, int bFlag, int bArg5);   // 0x0000000140362700
void sub_00000001403640F0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001403640F0

inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

inline D2PlayerPetEntryStrc* PLAYERPETS_GetEntry(unsigned char nVersion, D2PlayerPetListStrc* pPetList, int nPetType)
{
    if (nPetType >= 0 && nPetType < DATATBLS_GetDataTables(nVersion)->nPetTypeCount)
        return &pPetList->pEntries[nPetType];
    return nullptr;
}

// Drops the player's pets of every type, those of type 7 for good, and refreshes the player.
// 0x0000000140362DC0
void PLAYERPETS_RemoveAll(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    D2_ASSERT(pPlayerData);
    D2PlayerPetListStrc* pPetList = pPlayerData->pPetList;
    if (!pPetList)
        return;
    for (int nPetType = 1; nPetType < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nPetTypeCount; ++nPetType)
        sub_0000000140362700(pGame, pPlayer, PLAYERPETS_GetEntry(pGame->nItemsTxtVersion, pPetList, nPetType), nPetType == 7, nPetType == 7);
    sub_00000001403640F0(pGame, pPlayer);
}
