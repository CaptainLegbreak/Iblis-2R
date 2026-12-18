// 0x0000000140500340  D2Game\src\Player\PlayerPets.cpp
// D2R-only (pets). Stores three values (+0x08..+0x10) on every pet of a class with the given id, in the player's
// pet lists (player data +0x98).

struct D2UnitStrc;

struct PlayerPet
{
    char _unk0x00[0x04];
    int nPetId;                                        // +0x04
    int nValues[3];                                    // +0x08
    char _unk0x14[0x18 - 0x14];
    PlayerPet* pNext;                                  // +0x18
};

struct PlayerPetList
{
    PlayerPet* pHead;                                  // +0x00
};

struct PlayerPetLists;

struct D2PlayerDataStrc
{
    char _unk0x00[0x98];
    PlayerPetLists* pPets;                             // +0x98
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
PlayerPetList* sub_00000001405013F0_GetPetList(unsigned char nDataFlag, PlayerPetLists* pLists, int nPetClass);   // 0x00000001405013F0

// 0x0000000140500340
void sub_0000000140500340_SetPetValues(D2UnitStrc* pUnit, int nPetClass, int nPetId, const int* pValues)
{
    PlayerPetLists* pLists = UNITS_GetPlayerData(pUnit)->pPets;
    if (!pLists)
    {
        return;
    }

    PlayerPetList* pList = sub_00000001405013F0_GetPetList(UNITS_GetDataSet(pUnit), pLists, nPetClass);
    if (!pList)
    {
        return;
    }

    for (PlayerPet* pPet = pList->pHead; pPet; pPet = pPet->pNext)
    {
        if (pPet->nPetId == nPetId)
        {
            pPet->nValues[0] = pValues[0];
            pPet->nValues[1] = pValues[1];
            pPet->nValues[2] = pValues[2];
        }
    }
}
