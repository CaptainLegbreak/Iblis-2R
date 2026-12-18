// 0x00000001405003E0  Source/D2Game/Player/PlayerPets.cpp
// D2R-only (player pets). Whether the player's pet with the given id, searched under every pet type from 1, has any
// of the given flags (+0x00 of its node). Shape of 0x1404FF2D0, with the pet list re-read on every pass.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2DataTablesStrc
{
    unsigned char pad0000[0x12E0];
    unsigned long long nPetTypeTxtRecordCount;         // +0x12E0
};

struct D2PlayerPetNodeStrc
{
    unsigned int nFlags;                               // +0x00
    int nPetId;                                        // +0x04
    unsigned char aData[0x18 - 0x08];                  // +0x08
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
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet);   // 0x0000000140300A90
D2PlayerPetEntryStrc* sub_00000001405013F0_GetEntry(unsigned char nDataSet, D2PlayerPetListStrc* pPetList, int nPetType);   // 0x00000001405013F0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001405003E0
bool sub_00000001405003E0_PetHasFlags(D2UnitStrc* pPlayer, int nPetId, unsigned int nFlags)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
#line 1016 "D2Game\\src\\Player\\PlayerPets.cpp"
    D2_ASSERT(pPlayerData);

    if (pPlayerData->pPetList)
    {
        for (int nPetType = 1; nPetType < NarrowCast<int>(DATATBLS_GetDataTables(UNITS_GetDataSet(pPlayer))->nPetTypeTxtRecordCount); ++nPetType)
        {
            D2PlayerPetListStrc* pPetList = pPlayerData->pPetList;
            const unsigned char nDataSet = UNITS_GetDataSet(pPlayer);
            D2PlayerPetEntryStrc* pEntry = sub_00000001405013F0_GetEntry(nDataSet, pPetList, nPetType);
            if (pEntry)
            {
                for (D2PlayerPetNodeStrc* pPet = pEntry->pPets; pPet; pPet = pPet->pNext)
                {
                    if (pPet->nPetId == nPetId)
                    {
                        return (pPet->nFlags & nFlags) != 0;
                    }
                }
            }
        }
    }

    return false;
}
