// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct Record_140362190;
struct D2PlayerDataStrc
{
    char unk0x00[0x98];
    Record_140362190** ppPetLists;          // 0x98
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

struct D2PetInfoStrc
{
    int nValue00;                           // 0x00
    int nValue04;                           // 0x04
    int nValue08;                           // 0x08
};
struct D2PetArgStrc
{
    int nPetGUID;                           // 0x00
    int nUnitGUID;                          // 0x04
    unsigned short nPetClass;               // 0x08
    unsigned short nUnused;                 // 0x0A
    int nPetType;                           // 0x0C
    D2PetInfoStrc tPetInfo;                 // 0x10
};
void sub_0000000140362A50(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetType);   // 0x0000000140362A50
void sub_0000000140363180(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetType, int nBaseMax, bool bUpdate);   // 0x0000000140363180
Record_140362190* sub_0000000140362190(unsigned char nVersion, Record_140362190** ppRecords, int nIndex);   // 0x0000000140362190
bool sub_0000000140363730(D2GameStrc* pGame, D2UnitStrc* pPlayer, Record_140362190* pEntry, D2UnitStrc* pPet, const D2PetInfoStrc* pPetInfo);   // 0x0000000140363730
void sub_00000001403638D0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);   // 0x00000001403638D0
void sub_0000000140378EF0(D2GameStrc* pGame, void (*pfnCallback)(D2GameStrc*, D2UnitStrc*, void*), void* pArg);   // 0x0000000140378EF0

inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

// Adds a pet to the player's list of its type and tells every player about it.
// 0x0000000140363A00
void PLAYERPETS_AddPet(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet, int nPetType, int nPetMax, const D2PetInfoStrc* pPetInfo)
{
    if (!pPlayer || pPlayer->dwUnitType != 0 || nPetType <= 0)
        return;
    if (nPetType >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nPetTypeCount)
        return;
    sub_0000000140362A50(pGame, pPlayer, nPetType);
    sub_0000000140363180(pGame, pPlayer, nPetType, nPetMax, true);
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    if (!pPlayerData || !pPlayerData->ppPetLists)
        return;
    Record_140362190* pEntry = sub_0000000140362190(pGame->nItemsTxtVersion, pPlayerData->ppPetLists, nPetType);
    if (!pEntry || !sub_0000000140363730(pGame, pPlayer, pEntry, pPet, pPetInfo))
        return;
    D2PetArgStrc tArg;
    tArg.nPetType = nPetType;
    tArg.nUnused = 0;
    tArg.nPetGUID = UNITS_GetUnitId(pPet);
    tArg.nPetClass = static_cast<unsigned short>(UNITS_GetClassId(pPet));
    tArg.nUnitGUID = pPlayer->id;
    tArg.tPetInfo.nValue08 = pPetInfo->nValue08;
    tArg.tPetInfo.nValue00 = pPetInfo->nValue00;
    tArg.tPetInfo.nValue04 = pPetInfo->nValue04;
    sub_0000000140378EF0(pGame, sub_00000001403638D0, &tArg);
}
