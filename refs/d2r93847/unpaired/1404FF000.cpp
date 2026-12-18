// 0x00000001404FF000  Source/D2Game/Player/PlayerPets.cpp
// D2R-only (player pets). Runs 0x140501120 over the player's entry for every pet type from 1 (with type 7 flagged
// twice), then 0x1405005A0 for the player. The PetType.txt count goes through Fog's NarrowCast.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

struct D2DataTablesStrc
{
    unsigned char pad0000[0x12E0];
    unsigned long long nPetTypeTxtRecordCount;         // +0x12E0
};

struct D2PlayerPetNodeStrc
{
    unsigned char pad0000[0x04];
    int nPetId;                                        // +0x04
    unsigned char pad0008[0x18 - 0x08];
    D2PlayerPetNodeStrc* pNext;                        // +0x18
};

struct D2PlayerPetEntryStrc
{
    D2PlayerPetNodeStrc* pPets;                        // +0x00
    int nValue;                                        // +0x08
    unsigned char pad000C[0x04];
    D2PlayerPetEntryStrc* pLinked;                     // +0x10
    D2PlayerPetEntryStrc* pNext;                       // +0x18
};

struct D2PlayerPetListStrc;

struct D2PlayerDataStrc
{
    unsigned char pad0000[0x98];
    D2PlayerPetListStrc* pPetList;                     // +0x98
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet);   // 0x0000000140300A90
D2PlayerPetEntryStrc* sub_00000001405013F0_GetEntry(unsigned char nDataSet, D2PlayerPetListStrc* pPetList, int nPetType);   // 0x00000001405013F0
void sub_0000000140501120(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2PlayerPetEntryStrc* pEntry, int bFlag1, int bFlag2);   // 0x0000000140501120
void sub_00000001405005A0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001405005A0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001404FF000
void sub_00000001404FF000_UpdatePets(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
#line 466 "D2Game\\src\\Player\\PlayerPets.cpp"
    D2_ASSERT(pPlayerData);

    D2PlayerPetListStrc* pPetList = pPlayerData->pPetList;
    if (!pPetList)
    {
        return;
    }

    for (int nPetType = 1; nPetType < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nPetTypeTxtRecordCount); ++nPetType)
    {
        const int bType7 = nPetType == 7;
        sub_0000000140501120(pGame, pPlayer, sub_00000001405013F0_GetEntry(pGame->nDataSet, pPetList, nPetType), bType7, bType7);
    }

    sub_00000001405005A0(pGame, pPlayer);
}
