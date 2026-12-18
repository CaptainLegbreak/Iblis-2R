// 0x00000001404FF1A0  Source/D2Game/Player/PlayerPets.cpp
// D2R-only (player pets). The first of the player's pets under a pet type that is live (flag 1 clear), or any pet
// when asked, as a server unit; null otherwise. The type is asserted against PetType.txt (count through NarrowCast).
#include "D2Assert.h"

struct D2DataTables
{
    unsigned char pad0000[0x12E0];
    unsigned long long nPetTypeTxtRecordCount;         // +0x12E0
};

struct D2UnitStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

struct D2PlayerPetNodeStrc
{
    unsigned int nFlags;                               // +0x00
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
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014048FE80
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

// 0x00000001404FF1A0
D2UnitStrc* sub_00000001404FF1A0_GetFirstPet(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetType, int bAny)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    if (!pPlayerData)
    {
        return nullptr;
    }

#line 1627 "D2Game\\src\\Player\\PlayerPets.cpp"
    D2_ASSERT(nPetType < DATATBLS_GetPetTypeCount(pGame->nDataSet));
    if (nPetType < 0 || nPetType >= DATATBLS_GetPetTypeCount(pGame->nDataSet))
    {
        return nullptr;
    }

    D2PlayerPetListStrc* pPetList = pPlayerData->pPetList;
    if (!pPetList)
    {
        return nullptr;
    }

    D2PlayerPetEntryStrc* pEntry = &pPetList->pEntries[nPetType];
    if (!pEntry)
    {
        return nullptr;
    }

    for (D2PlayerPetNodeStrc* pNode = pEntry->pPets; pNode; pNode = pNode->pNext)
    {
        if (bAny || !(pNode->nFlags & 1))
        {
            return SUNIT_GetServerUnit(pGame, 1, pNode->nPetId);
        }
    }

    return nullptr;
}
