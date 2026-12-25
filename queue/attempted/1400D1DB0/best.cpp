#include "D2Assert.h"

struct Unit
{
    char pad00[8];
    int nUnitId;                            // 0x08
};
struct Node_00000001400E7DA0
{
    int nId;                                // 0x00
    Node_00000001400E7DA0* pNext;           // 0x08
};
struct Relation_140111770
{
    int nId;                                // 0x00
    int nFlags;                             // 0x04
    Relation_140111770* pNext;              // 0x08
};
struct Relations_140111770
{
    Relation_140111770* pFirst;             // 0x00
};
struct Unit_00000001400E7DA0
{
    char pad00[0x48];
    int nId;                                // 0x48
    char pad4C[0x58 - 0x4C];
    unsigned short wLevel;                  // 0x58
    unsigned short wPartyId;                // 0x5A
    char pad5C[0x70 - 0x5C];
    Relations_140111770* pLinks;            // 0x70
    Node_00000001400E7DA0* pNodes;          // 0x78
    char pad80[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;           // 0x148
};
extern Unit_00000001400E7DA0* g_0000000141DE5628;   // 0x0000000141DE5628
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
void sub_00000001401117D0(int nId, int nOther);   // 0x00000001401117D0
Unit_00000001400E7DA0* sub_00000001400D1C50();   // 0x00000001400D1C50
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50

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
    Unit_00000001400E7DA0* pUnit = g_0000000141DE5628;
    if (nId == -1)
        return nullptr;
    for (; pUnit; pUnit = pUnit->pNext)
    {
        if (HasNode(pUnit, nId))
            return pUnit;
    }
    return nullptr;
}
// Defined here as LTCG saw it: the caller keeps the second id in edx across the call.
static __declspec(noinline) Relation_140111770* sub_0000000140111770(int nId, int nOtherId)   // 0x0000000140111770
{
    Unit_00000001400E7DA0* pUnit = FindUnit(nId);
    if (!pUnit)
        return nullptr;
    Relations_140111770* pLinks = pUnit->pLinks;
    if (!pLinks || nId == nOtherId)
        return nullptr;
    for (Relation_140111770* pNode = pLinks->pFirst; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nOtherId)
            return pNode;
    }
    return nullptr;
}

inline int CLIENT_CheckRelation(int nOwner, int nOther, unsigned long long nMask)
{
    Relation_140111770* pRelation = sub_0000000140111770(nOwner, nOther);
    return pRelation ? pRelation->nFlags & nMask : 0;
}
inline int CLIENT_GetPlayerId()
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    return pPlayer ? pPlayer->nUnitId : -1;
}
inline void ToggleHostile(int nId, int nOther)
{
    sub_00000001401117D0(nId, nOther);
    Relation_140111770* pRelation = sub_0000000140111770(nId, nOther);
    if (pRelation)
    {
        if (!(pRelation->nFlags & 8))
            pRelation->nFlags |= 8;
        else
            pRelation->nFlags &= ~8;
    }
}

#pragma pack(push, 1)
struct Packet_1400D1DB0
{
    unsigned char nHeader;                  // 0x00
    unsigned char nButton;                  // 0x01
    int nId;                                // 0x02
};
#pragma pack(pop)

// Declares the player hostile to another one, or takes it back, and tells the server; a player who shares the
// party leaves it then. Below level 9 only taking it back is allowed.
// 0x00000001400D1DB0
void sub_00000001400D1DB0(Unit_00000001400E7DA0* pMember)
{
    const int nPlayerId = CLIENT_GetPlayerId();
    if (!pMember)
        return;
    if (!CLIENT_CheckRelation(nPlayerId, pMember->nId, 8) && pMember->wLevel < 9)
        return;
    ToggleHostile(CLIENT_GetPlayerId(), pMember->nId);

    Packet_1400D1DB0 tPacket;
    tPacket.nHeader = 0x4F;
    tPacket.nButton = 3;
    tPacket.nId = pMember->nId;
    if (CLIENT_CheckRelation(nPlayerId, tPacket.nId, 8))
        tPacket.nButton = 0x83;
    sub_0000000140120D50(&tPacket, sizeof(tPacket));

    if (CLIENT_CheckRelation(nPlayerId, pMember->nId, 8) && pMember->wPartyId != 0xFFFF)
    {
        Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
        Unit_00000001400E7DA0* pOwn = pPlayer ? FindUnit(pPlayer->nUnitId) : nullptr;
        D2_ASSERT(pOwn);
        if (pOwn->wPartyId == pMember->wPartyId)
            sub_00000001400D1C50();
    }
}
