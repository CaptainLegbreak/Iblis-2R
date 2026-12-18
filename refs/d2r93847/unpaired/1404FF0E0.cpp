// 0x00000001404FF0E0  Source/D2Game/Player/PlayerPets.cpp
// D2R-only (player pets). The value (+0x08) of the player's entry for a pet type, or of the entry it points to at
// +0x10 when asked and present; 0 for a type outside PetType.txt or a player without a pet list. The count goes
// through Fog's NarrowCast, as in 0x140520F80 (its caller).
#include "D2Assert.h"

struct D2UnitStrc;

struct D2DataTablesStrc
{
    unsigned char pad0000[0x12E0];
    unsigned long long nPetTypeTxtRecordCount;         // +0x12E0
};

struct D2PlayerPetEntryStrc
{
    unsigned char pad0000[0x08];
    int nValue;                                        // +0x08
    unsigned char pad000C[0x04];
    D2PlayerPetEntryStrc* pLinked;                     // +0x10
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

// 0x00000001404FF0E0
int sub_00000001404FF0E0_GetPetValue(D2UnitStrc* pPlayer, int nPetType, bool bLinked)
{
    if (nPetType > 0 && nPetType < NarrowCast<int>(DATATBLS_GetDataTables(UNITS_GetDataSet(pPlayer))->nPetTypeTxtRecordCount))
    {
        D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
        if (pPlayerData && pPlayerData->pPetList)
        {
            D2PlayerPetEntryStrc* pEntry = sub_00000001405013F0_GetEntry(UNITS_GetDataSet(pPlayer), pPlayerData->pPetList, nPetType);
            if (bLinked && pEntry->pLinked)
            {
                return pEntry->pLinked->nValue;
            }

            return pEntry->nValue;
        }
    }

    return 0;
}
