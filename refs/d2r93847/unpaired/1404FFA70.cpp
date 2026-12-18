// 0x00000001404FFA70  Source/D2Game/Player/PlayerPets.cpp
// D2R-only (player pets). Calls the callback for each live pet (flag 1 clear at +0x00 of its node) the player has
// under a pet type, and, when asked, under the other types of its group (as 0x1404FF8C0 walks them).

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
D2PlayerPetEntryStrc* sub_00000001405013F0_GetEntry(unsigned char nDataSet, D2PlayerPetListStrc* pPetList, int nPetType);   // 0x00000001405013F0

typedef void (*PlayerPetCallback)(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet, void* pContext);

// 0x00000001404FFA70
void sub_00000001404FFA70_ForEachPet(D2GameStrc* pGame, D2UnitStrc* pPlayer, PlayerPetCallback pfCallback, void* pContext, int nPetType, bool bSameGroup)
{
    D2PlayerPetListStrc* pPetList = UNITS_GetPlayerData(pPlayer)->pPetList;
    if (!pPetList)
    {
        return;
    }

    D2PlayerPetEntryStrc* pEntry = sub_00000001405013F0_GetEntry(pGame->nDataSet, pPetList, nPetType);
    if (!pEntry)
    {
        return;
    }

    D2PlayerPetNodeStrc* pNext;
    for (D2PlayerPetNodeStrc* pNode = pEntry->pPets; pNode; pNode = pNext)
    {
        pNext = pNode->pNext;
        if (!(pNode->nFlags & 1))
        {
            D2UnitStrc* pPet = SUNIT_GetServerUnit(pGame, 1, pNode->nPetId);
            if (pPet)
            {
                pfCallback(pGame, pPlayer, pPet, pContext);
            }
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

            for (D2PlayerPetNodeStrc* pNode = pOther->pPets; pNode; pNode = pNext)
            {
                pNext = pNode->pNext;
                if (!(pNode->nFlags & 1))
                {
                    D2UnitStrc* pPet = SUNIT_GetServerUnit(pGame, 1, pNode->nPetId);
                    if (pPet)
                    {
                        pfCallback(pGame, pPlayer, pPet, pContext);
                    }
                }
            }
        }
    }
}
