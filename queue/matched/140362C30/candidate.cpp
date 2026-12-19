// Ported from D2R 93847 0x0000000140501BC0 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// 0x0000000140362C30  D2Game\src\Player\PlayerPets.cpp
// D2R-only (player pets). Removes a player's pets of one type until the type and its group fit their maximums
// raised by nDelta; with no maximum set (and a group that fits) the flagged pets (flag 2) are kept and the
// maximum becomes the current count, raising the group's. Structures as the verified PlayerPets functions name them.

struct D2UnitStrc;
struct D2GameStrc;

struct D2PlayerPetNodeStrc
{
    unsigned int nFlags;
    int nPetId;
    unsigned char pad0008[0x10];
    D2PlayerPetNodeStrc* pNext;
};

struct D2PlayerPetGroupStrc
{
    unsigned char pad0000[0x4];
    int nMax;
    int nCount;
};

struct D2PlayerPetEntryStrc
{
    D2PlayerPetNodeStrc* pPets;
    int nCount;
    int nMax;
    D2PlayerPetGroupStrc* pGroup;
};

void sub_00000001403632B0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetId, int nValue); // 0x00000001403632B0
// iblis: differs D2UnitStrc is D2MOO's name for the unit; the other unit declares it with a placeholder struct

static __forceinline int Max(int a, int b)
{
    return (b > a) ? b : a;
}

// 0x0000000140362C30
void sub_0000000140362C30_TrimPets(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2PlayerPetEntryStrc* pEntry, int nDelta)
{
    D2PlayerPetGroupStrc* pGroup = pEntry->pGroup;
    const int nMax = pEntry->nMax;
    const int nLimit = Max(nMax + nDelta, 0);
    const int nGroupLimit = pGroup ? Max(pGroup->nMax + nDelta, 0) : 0;

    const bool bUnlimited = !nMax && (!pGroup || !pGroup->nMax || pGroup->nCount <= nGroupLimit);

    D2PlayerPetNodeStrc* pNode = pEntry->pPets;
    while (pNode && pEntry->nCount > 0 && (pEntry->nCount > nLimit || (pGroup && pGroup->nCount > nGroupLimit)))
    {
        if (bUnlimited && (pNode->nFlags & 2))
        {
            pNode = pNode->pNext;
        }
        else
        {
            sub_00000001403632B0(pGame, pPlayer, pNode->nPetId, 1);
            pNode = pEntry->pPets;
        }
    }

    if (bUnlimited)
    {
        pEntry->nMax = pEntry->nCount;
        if (pGroup)
            pGroup->nMax = Max(pGroup->nMax, pEntry->nMax);
    }
}
