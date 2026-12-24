struct Unit
{
    int type;                               // 0x000
    char unk0x004[0x124 - 0x004];
    unsigned int flags;                     // 0x124
};

Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void SetStat(Unit*,int,int,unsigned short); // 0x0000000140254410
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Node_00000001400E7DA0 { int nId; Node_00000001400E7DA0* pNext; };
struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;
    int nValue;                              // 0x4C
    char pad50[0x78 - 0x50];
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

// The party member with this id (inlined 0x1400E7DA0).
__forceinline Unit_00000001400E7DA0* FindMember_140102800(const int& nId)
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

#pragma pack(push, 1)
struct Packet_140102800
{
    unsigned char nType;                    // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitId;                            // 0x02
    unsigned char nLifePercent;             // 0x06
};
#pragma pack(pop)

// The server's life update for another unit: a monster gets its life stat set, anyone else in the party list gets
// the life shown as a percentage.
// 0x0000000140102800
void sub_0000000140102800(Packet_140102800* pPacket)
{
    Unit* pUnit = sub_000000014006DD30(pPacket->nUnitId, pPacket->nUnitType);
    if (!pUnit || pUnit == sub_0000000140073B10(g_PlayerIndex) || (pUnit->flags & 0x200))
        return;
    int nLife = pPacket->nLifePercent;
    if (pUnit->type == 1)
    {
        SetStat(pUnit, 6, nLife << 8, 0);
        return;
    }
    int nPercent = pPacket->nLifePercent * 100 / 128;
    Unit_00000001400E7DA0* pMember = FindMember_140102800(pPacket->nUnitId);
    if (pMember)
        pMember->nValue = (unsigned char)nPercent;
}
