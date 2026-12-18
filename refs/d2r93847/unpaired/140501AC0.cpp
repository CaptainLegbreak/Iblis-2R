// 0x0000000140501AC0  D2Game\src\Player\PlayerPets.cpp
// D2R-only (player pets). Trims a pet type to its maximum (0x140501BC0), then, while its group is still over its
// maximum, trims the group's other types too, asserting every count fits. Structures as the verified PlayerPets
// functions name them.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;
struct D2PlayerPetNodeStrc;
struct D2PlayerPetEntryStrc;

struct D2PlayerPetGroupStrc
{
    unsigned char pad0000[0x4];
    int nMax;
    int nCount;
    unsigned char pad000C[0x4];
    D2PlayerPetEntryStrc* pFirst;
};

struct D2PlayerPetEntryStrc
{
    D2PlayerPetNodeStrc* pPets;
    int nCount;
    int nMax;
    D2PlayerPetGroupStrc* pGroup;
    D2PlayerPetEntryStrc* pNext;
};

void sub_0000000140501BC0_TrimPets(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2PlayerPetEntryStrc* pEntry, int nDelta); // 0x0000000140501BC0

// 0x0000000140501AC0
void sub_0000000140501AC0_TrimPetsAndGroup(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2PlayerPetEntryStrc* pEntry)
{
    D2PlayerPetGroupStrc* pGroup = pEntry->pGroup;
    sub_0000000140501BC0_TrimPets(pGame, pPlayer, pEntry, 0);
#line 436 "D2Game\\src\\Player\\PlayerPets.cpp"
    D2_ASSERT(pEntry->nCount <= pEntry->nMax);

    if (!pGroup)
        return;

    for (D2PlayerPetEntryStrc* pMember = pGroup->pFirst; pMember && pGroup->nCount > pGroup->nMax; pMember = pMember->pNext)
    {
        if (pMember != pEntry)
        {
            sub_0000000140501BC0_TrimPets(pGame, pPlayer, pMember, 0);
#line 447 "D2Game\\src\\Player\\PlayerPets.cpp"
            D2_ASSERT(pMember->nCount <= pMember->nMax);
#line 448 "D2Game\\src\\Player\\PlayerPets.cpp"
            D2_ASSERT(pMember->nCount <= pGroup->nCount);
        }
    }

#line 453 "D2Game\\src\\Player\\PlayerPets.cpp"
    D2_ASSERT(pEntry->nCount <= pGroup->nCount);
#line 454 "D2Game\\src\\Player\\PlayerPets.cpp"
    D2_ASSERT(pGroup->nCount <= pGroup->nMax);
}
