// 0x00000001404FF8C0  Source/D2Game/Player/PlayerPets.cpp
// D2R-only (player pets). Whether the player has a pet with the given id under a pet type, or, when asked, under any
// other type of the same group (the type's entry links to its group at +0x10, the group's entries chain at +0x18).

struct D2UnitStrc;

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
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2PlayerPetEntryStrc* sub_00000001405013F0_GetEntry(unsigned char nDataSet, D2PlayerPetListStrc* pPetList, int nPetType);   // 0x00000001405013F0

// 0x00000001404FF8C0
bool sub_00000001404FF8C0_HasPet(D2UnitStrc* pPlayer, int nPetId, int nPetType, bool bSameGroup)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    if (!pPlayerData || !pPlayerData->pPetList)
    {
        return false;
    }

    D2PlayerPetEntryStrc* pEntry = sub_00000001405013F0_GetEntry(UNITS_GetDataSet(pPlayer), pPlayerData->pPetList, nPetType);
    if (!pEntry)
    {
        return false;
    }

    for (D2PlayerPetNodeStrc* pPet = pEntry->pPets; pPet; pPet = pPet->pNext)
    {
        if (pPet->nPetId == nPetId)
        {
            return true;
        }
    }

    if (bSameGroup && pEntry->pLinked)
    {
        for (D2PlayerPetEntryStrc* pOther = pEntry->pLinked->pLinked; pOther; pOther = pOther->pNext)
        {
            if (pOther == pEntry)
            {
                continue;
            }

            for (D2PlayerPetNodeStrc* pPet = pOther->pPets; pPet; pPet = pPet->pNext)
            {
                if (pPet->nPetId == nPetId)
                {
                    return true;
                }
            }
        }
    }

    return false;
}
