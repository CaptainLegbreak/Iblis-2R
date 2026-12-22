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

struct D2PetArgStrc
{
    int nPetGUID;                           // 0x00
    int nUnitGUID;                          // 0x04
    unsigned short nPetClass;               // 0x08
    unsigned short nUnused;                 // 0x0A
    int nPetType;                           // 0x0C
    int nValue00;                           // 0x10
    int nValue04;                           // 0x14
    int nValue08;                           // 0x18
};
void sub_00000001403638D0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);   // 0x00000001403638D0
void sub_0000000140378EF0(D2GameStrc* pGame, void (*pfnCallback)(D2GameStrc*, D2UnitStrc*, void*), void* pArg);   // 0x0000000140378EF0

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

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

// Marks a pet of the player as alive again and tells every player about it.
// 0x0000000140363DA0
int PLAYERPETS_MarkPetAlive(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    D2_ASSERT(pPlayerData);
    D2PlayerPetListStrc* pPetList = pPlayerData->pPetList;
    if (!pPetList)
        return 0;
    for (int nPetType = 1; nPetType < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nPetTypeCount; ++nPetType)
    {
        D2PlayerPetEntryStrc* pEntry = PLAYERPETS_GetEntry(pGame->nItemsTxtVersion, pPetList, nPetType);
        if (!pEntry)
            continue;
        for (D2PlayerPetNodeStrc* pNode = pEntry->pPets; pNode; pNode = pNode->pNext)
        {
            if (pNode->nPetId == UNITS_GetUnitId(pPet))
            {
                pNode->nFlags &= ~1u;
                D2PetArgStrc tArg;
                tArg.nUnused = 0;
                tArg.nPetType = nPetType;
                tArg.nPetGUID = pNode->nPetId;
                tArg.nPetClass = static_cast<unsigned short>(UNITS_GetClassId(pPet));
                tArg.nUnitGUID = pPlayer->id;
                tArg.nValue08 = pNode->nValue08;
                tArg.nValue00 = pNode->nValue00;
                tArg.nValue04 = pNode->nValue04;
                sub_0000000140378EF0(pGame, sub_00000001403638D0, &tArg);
                return 1;
            }
        }
    }
    return 0;
}
