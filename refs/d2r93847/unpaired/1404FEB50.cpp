// 0x00000001404FEB50  Source/D2Game/Player/PlayerPets.cpp
// D2R-only (player pets). Whether the player's pets of a type are at their limit (+0x08 count, +0x0C limit), or,
// when asked, the type's group is (+0x10: limit +0x04, count +0x08). Shape of 0x1404FF0E0.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2DataTablesStrc
{
    unsigned char pad0000[0x12E0];
    unsigned long long nPetTypeTxtRecordCount;         // +0x12E0
};

struct D2PlayerPetGroupStrc
{
    unsigned char pad0000[0x04];
    int nMax;                                          // +0x04
    int nCount;                                        // +0x08
};

struct D2PlayerPetEntryStrc
{
    unsigned char pad0000[0x08];
    int nCount;                                        // +0x08
    int nMax;                                          // +0x0C
    D2PlayerPetGroupStrc* pGroup;                      // +0x10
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

// 0x00000001404FEB50
int sub_00000001404FEB50_IsPetTypeFull(D2UnitStrc* pPlayer, int nPetType, bool bGroup)
{
    if (nPetType > 0 && nPetType < NarrowCast<int>(DATATBLS_GetDataTables(UNITS_GetDataSet(pPlayer))->nPetTypeTxtRecordCount))
    {
        D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
        if (pPlayerData && pPlayerData->pPetList)
        {
            D2PlayerPetEntryStrc* pEntry = sub_00000001405013F0_GetEntry(UNITS_GetDataSet(pPlayer), pPlayerData->pPetList, nPetType);
            if (pEntry)
            {
                if (pEntry->nCount >= pEntry->nMax)
                {
                    return 1;
                }

                if (bGroup && pEntry->pGroup && pEntry->pGroup->nCount >= pEntry->pGroup->nMax)
                {
                    return 1;
                }
            }
        }
    }

    return 0;
}
