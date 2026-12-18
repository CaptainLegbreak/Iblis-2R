// 0x00000001405004D0  Source/D2Game/Player/PlayerPets.cpp
// D2R-only (player pets). Finds a pet's type among the player's (0x1404FF3B0); unless it is type 7, calls
// 0x1404FFD30 for it first; then whether the pet is still listed under that type.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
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
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int sub_00000001404FF3B0_FindPetType(D2UnitStrc* pPlayer, int nPetId);   // 0x00000001404FF3B0
void sub_00000001404FFD30(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetId, int nValue);   // 0x00000001404FFD30
D2PlayerPetEntryStrc* sub_00000001405013F0_GetEntry(unsigned char nDataSet, D2PlayerPetListStrc* pPetList, int nPetType);   // 0x00000001405013F0

// 0x00000001405004D0
int sub_00000001405004D0_CheckPet(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
#line 728 "D2Game\\src\\Player\\PlayerPets.cpp"
    D2_ASSERT(pPlayerData);

#line 730 "D2Game\\src\\Player\\PlayerPets.cpp"
    const int nPetId = UNITS_GetUnitId(pPet, __FILE__, __LINE__);
    D2PlayerPetListStrc* pPetList = pPlayerData->pPetList;
    if (!pPetList)
    {
        return 0;
    }

    const int nPetType = sub_00000001404FF3B0_FindPetType(pPlayer, nPetId);
    if (nPetType != 7)
    {
        sub_00000001404FFD30(pGame, pPlayer, nPetId, 0);
    }

    D2PlayerPetEntryStrc* pEntry = sub_00000001405013F0_GetEntry(pGame->nDataSet, pPetList, nPetType);
    if (!pEntry)
    {
        return 0;
    }

    for (D2PlayerPetNodeStrc* pNode = pEntry->pPets; pNode; pNode = pNode->pNext)
    {
        if (pNode->nPetId == nPetId)
        {
            return 1;
        }
    }

    return 0;
}
