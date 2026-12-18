// 0x00000001404FF480  Source/D2Game/Player/PlayerPets.cpp
// D2R-only (player pets). Sums one int (+0x08) over the player's pet type entries, one per PetType.txt record;
// returns 0 when the player has no pet list. The count goes through Fog's NarrowCast (as in the verified 0x140520F80).
#include "D2Assert.h"

struct D2UnitStrc;

struct D2DataTables
{
    unsigned char pad0000[0x12E0];
    unsigned long long nPetTypeTxtRecordCount;         // +0x12E0
};

struct D2PlayerPetEntryStrc
{
    unsigned char pad0000[0x08];
    int nValue;                                        // +0x08
    unsigned char pad000C[0x20 - 0x0C];
};

struct D2PlayerPetListStrc
{
    D2PlayerPetEntryStrc* pEntries;                    // +0x00
};

struct D2PlayerDataStrc
{
    unsigned char pad0000[0x98];
    D2PlayerPetListStrc* pPetList;                     // +0x98
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

inline int DATATBLS_GetPetTypeCount(unsigned char nDataSet)
{
    return NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nPetTypeTxtRecordCount);
}

// 0x00000001404FF480
int sub_00000001404FF480_GetPetTotal(D2UnitStrc* pPlayer)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    int nTotal = 0;
    if (!pPlayerData)
    {
        return 0;
    }

    D2PlayerPetListStrc* pPetList = pPlayerData->pPetList;
    if (!pPetList)
    {
        return 0;
    }

    for (int i = 0; i < DATATBLS_GetPetTypeCount(UNITS_GetDataSet(pPlayer)); ++i)
    {
        nTotal += pPetList->pEntries[i].nValue;
    }

    return nTotal;
}
