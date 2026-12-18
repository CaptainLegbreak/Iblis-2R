// 0x00000001405014C0  D2Game\src\Player\PlayerPets.cpp
// D2R-only (pets). Calls the callback for each pet in a player's pet list that is a monster the game knows. Unless
// asked for all, pets with flag 1 are skipped. The next entry is read first, so the callback may remove one.

struct D2GameStrc;
struct D2UnitStrc;

struct PlayerPet
{
    unsigned int dwFlags;                              // +0x00
    int nUnitGUID;                                     // +0x04
    char _unk0x08[0x18 - 0x08];
    PlayerPet* pNext;                                  // +0x18
};

struct PlayerPetList
{
    PlayerPet* pHead;                                  // +0x00
};

typedef void (*PlayerPetCallback)(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, void* pContext);

D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80

// 0x00000001405014C0
void sub_00000001405014C0_ForEachPet(D2GameStrc* pGame, D2UnitStrc* pOwner, PlayerPetCallback pfCallback, void* pContext, PlayerPetList* pList, bool bAll)
{
    PlayerPet* pPet = pList->pHead;
    while (pPet)
    {
        PlayerPet* pNext = pPet->pNext;
        if (bAll || !(pPet->dwFlags & 1))
        {
            D2UnitStrc* pPetUnit = SUNIT_GetServerUnit(pGame, 1, pPet->nUnitGUID);
            if (pPetUnit)
            {
                pfCallback(pGame, pOwner, pPetUnit, pContext);
            }
        }
        pPet = pNext;
    }
}
