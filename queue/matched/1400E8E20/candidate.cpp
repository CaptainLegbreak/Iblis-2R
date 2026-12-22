// Toggles relation flags between the local player and another roster member: the flags are set when not all present
// yet, otherwise cleared.
#include "D2Assert.h"

struct Unit
{
    int type;
    char padding04[0x08 - 0x04];
    int id;                            // 0x08
};
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

void sub_0000000140132EF0(int nId, int nOther);   // 0x0000000140132EF0
int sub_0000000140132FE0(int nOwner, int nOther, int nFlag);   // 0x0000000140132FE0

struct Node_0000000140132E90 { int nId; unsigned int nFlags; Node_0000000140132E90* pNext; };
struct NodeList_0000000140132E90 { Node_0000000140132E90* pFirst; };
struct Node_00000001400E7DA0 { int nId; Node_00000001400E7DA0* pNext; };
struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;
    char pad4C[0x70 - 0x4C];
    NodeList_0000000140132E90* pLinks;
    Node_00000001400E7DA0* pNodes;
    char pad80[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;
};
extern Unit_00000001400E7DA0* g_0000000141ED4900;   // 0x0000000141ED4900

static bool HasNode(Unit_00000001400E7DA0* pUnit, int nId)
{
    if (pUnit->nId == nId)
        return true;
    for (Node_00000001400E7DA0* pNode = pUnit->pNodes; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId)
            return true;
    }
    return false;
}

static Unit_00000001400E7DA0* FindUnit(int nId)
{
    Unit_00000001400E7DA0* pUnit = g_0000000141ED4900;
    if (nId == -1)
        return nullptr;
    for (; pUnit; pUnit = pUnit->pNext)
    {
        if (HasNode(pUnit, nId))
            return pUnit;
    }
    return nullptr;
}

// The verified roster-link lookup, defined here (static, never inlined) so its clobbered registers are known.
__declspec(noinline)
// 0x0000000140132E90
static Node_0000000140132E90* sub_0000000140132E90(int nId, int nOtherId)
{
    Unit_00000001400E7DA0* pUnit = FindUnit(nId);
    if (!pUnit)
        return nullptr;
    NodeList_0000000140132E90* pLinks = pUnit->pLinks;
    if (!pLinks || nId == nOtherId)
        return nullptr;
    for (Node_0000000140132E90* pNode = pLinks->pFirst; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nOtherId)
            return pNode;
    }
    return nullptr;
}

// 0x00000001400E8E20
// non-original: __restrict, gives the original's order of loads and stores
void sub_00000001400E8E20(Unit_00000001400E7DA0* __restrict pMember, unsigned short wFlags)
{
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    int nPlayerId = !pPlayer ? -1 : pPlayer->id;
    D2_ASSERT(pMember);
    sub_0000000140132EF0(nPlayerId, pMember->nId);
    int bSet = sub_0000000140132FE0(nPlayerId, pMember->nId, wFlags) == 0;
    Node_0000000140132E90* pLink = sub_0000000140132E90(nPlayerId, pMember->nId);
    if (pLink)
    {
        if (bSet)
            pLink->nFlags |= wFlags;
        else
            pLink->nFlags &= ~wFlags;
    }
}
