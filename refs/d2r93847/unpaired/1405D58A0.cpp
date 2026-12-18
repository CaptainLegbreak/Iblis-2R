// 0x00000001405D58A0  Source/D2Game/Ai/AiPet.cpp
// D2R-only (pet AI). A unit visitor for the pet's target search: each target slot keeps the first unit that is in
// none of the slot's excluded states. A monster fills empty slots; a player fills a slot that takes players when the
// slot is empty, or holds a non-monster other than the searching pet, or the player is the pet's owner. A slot that
// also wants the owner's pets, still empty after the owner, makes the search continue over the owner's pets.
// Written from the disassembly.
struct D2GameStrc;
struct D2UnitStrc;

struct AiPetTargetSlot
{
    D2UnitStrc** ppTarget;                             // +0x00
    int* pExcludedStates;                              // +0x08
    unsigned long long nExcludedStates;                // +0x10
    unsigned char unk0x18[0x34];
    bool bTakesPlayers;                                // +0x4C
    bool bTakesOwnerPets;                              // +0x4D
    unsigned char unk0x4E[2];
};

struct AiPetTargetSlots
{
    AiPetTargetSlot* pData;
    unsigned long long nSize;

    AiPetTargetSlot* begin() const { return pData; }
    AiPetTargetSlot* end() const { return pData + nSize; }
};

struct AiPetTargetSearch
{
    AiPetTargetSlots* pSlots;                          // +0x00
    D2UnitStrc* pSelf;                                 // +0x08
    D2UnitStrc* pOwner;                                // +0x10
};

int sub_00000001405AB610(D2UnitStrc* pUnit);   // 0x00000001405AB610
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void sub_00000001405D5890(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, void* pContext);   // 0x00000001405D5890
void sub_00000001404FF990_ForEachPetType(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg1, void* pArg2, bool bFlag);   // 0x00000001404FF990

__forceinline bool AIPET_IsInAnyState(D2UnitStrc* pUnit, const AiPetTargetSlot& tSlot)
{
    const int* const pEnd = tSlot.pExcludedStates + tSlot.nExcludedStates;
    for (const int* pState = tSlot.pExcludedStates; pState != pEnd; ++pState)
    {
        if (STATES_CheckState(pUnit, *pState))
        {
            return true;
        }
    }
    return false;
}

// 0x00000001405D58A0
void sub_00000001405D58A0_VisitPetTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, AiPetTargetSearch* pSearch)
{
    if (!pUnit || sub_00000001405AB610(pSearch->pSelf) > 1024)
    {
        return;
    }

    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    {
        bool bSearchOwnerPets = false;
        for (AiPetTargetSlot& tSlot : *pSearch->pSlots)
        {
            D2UnitStrc* pOwner = pSearch->pOwner;
            D2UnitStrc* pCurrent = *tSlot.ppTarget;
            if ((!pCurrent || (pCurrent != pSearch->pSelf && pUnit != pOwner)) && tSlot.bTakesPlayers
                && (!pCurrent || UNITS_GetUnitType(pCurrent) == 1 || pUnit == pOwner))
            {
                if (!AIPET_IsInAnyState(pUnit, tSlot))
                {
                    *tSlot.ppTarget = pUnit;
                }

                if (tSlot.bTakesOwnerPets && !*tSlot.ppTarget && pUnit == pOwner)
                {
                    bSearchOwnerPets = true;
                }
            }
        }

        if (bSearchOwnerPets)
        {
            sub_00000001404FF990_ForEachPetType(pGame, pUnit, (void*)sub_00000001405D5890, pSearch, false);
        }
        break;
    }
    case 1:
        for (AiPetTargetSlot& tSlot : *pSearch->pSlots)
        {
            if (!*tSlot.ppTarget && !AIPET_IsInAnyState(pUnit, tSlot))
            {
                *tSlot.ppTarget = pUnit;
            }
        }
        break;
    }
}
