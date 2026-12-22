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

struct Path{unsigned short pad,x,pad2,y;char gap[8];int staticX,staticY;};
struct D2UnitStrc{int type;char gap[0x34];Path* path;};
inline int X(D2UnitStrc* u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
inline int Y(D2UnitStrc* u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
int sub_0000000140413030(D2UnitStrc*,int,int); // 0x0000000140413030
unsigned int STATES_CheckState(D2UnitStrc*,int); // 0x000000014029D380
void OwnerPet(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,void*); // 0x00000001404B9AD0
// iblis: differs the callback is written with the types its caller passes
void IteratePets(D2GameStrc*,D2UnitStrc*,void(*)(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,void*),void*,bool); // 0x0000000140365260
// iblis: differs the callback is written with the types its caller passes
// Legacy permitted93847source includes fifth IteratePets flag; retained here rather than suppressing observed source formal.
// Actual CLIENTS_GetUnitX/Y family from Codex Unknown_0045AE90.cpp: no Unit assert; ordinary path getters, as independently matched gameplay caller496170.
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

// 0x00000001404B9AE0
void sub_00000001404B9AE0(D2GameStrc* pGame, D2UnitStrc* pUnit, AiPetTargetSearch* pSearch)
{
    if (!pUnit) return;
    int y=Y(pUnit),x=X(pUnit);
    if (sub_0000000140413030(pSearch->pSelf,x,y) > 1024)
    {
        return;
    }

    switch (pUnit->type)
    {
    case 0:
    {
        bool bSearchOwnerPets = false;
        for (AiPetTargetSlot& tSlot : *pSearch->pSlots)
        {
            D2UnitStrc* pOwner = pSearch->pOwner;
            D2UnitStrc* pCurrent = *tSlot.ppTarget;
            if ((!pCurrent || (pCurrent != pSearch->pSelf && pUnit != pOwner)) && tSlot.bTakesPlayers
                && (!pCurrent || (*tSlot.ppTarget)->type == 1 || pUnit == pOwner))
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
            IteratePets(pGame,pUnit,OwnerPet,pSearch,false);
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
