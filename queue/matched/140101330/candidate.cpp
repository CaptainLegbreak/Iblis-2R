struct Node_00000001400E7DA0 { int nId; Node_00000001400E7DA0* pNext; };
struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;
    char pad4C[0x5A - 0x4C];
    unsigned short wPartyId;   // 0x5A
    char pad5C[0x68 - 0x5C];
    int nRelation;             // 0x68
    char pad6C[0x78 - 0x6C];
    Node_00000001400E7DA0* pNodes;
    char pad80[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;
};
extern Unit_00000001400E7DA0* g_0000000141ED4900;   // 0x0000000141ED4900

unsigned long long sub_00000001400649B0(const char*, unsigned long long);   // 0x00000001400649B0
struct Unit { char pad0[8]; int nId; };
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
int sub_0000000140132FE0(int nOwner, int nOther, int nFlag);   // 0x0000000140132FE0
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400AA5C0();   // 0x00000001400AA5C0
int sub_0000000140823E40(void* pSetting);   // 0x0000000140823E40
// iblis: differs this caller tests the returned int
extern int g_00000001419D50AC;   // 0x00000001419D50AC
extern int g_0000000141ED48EC;   // 0x0000000141ED48EC

struct Message { unsigned long long target, action; void* data; bool flag; };
struct UI { void** table; };
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

#pragma pack(push, 1)
struct Packet_1401014B0
{
    unsigned char nType;                    // 0x00
    int nId;                                // 0x01
    unsigned char nRelation;                // 0x05
};
#pragma pack(pop)

static bool HasNode_00000001400E7DA0(Unit_00000001400E7DA0* pUnit, int nId)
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

static Unit_00000001400E7DA0* FindUnit_00000001400E7DA0(int nId)
{
    Unit_00000001400E7DA0* pUnit = g_0000000141ED4900;
    if (nId == -1)
        return nullptr;
    for (; pUnit; pUnit = pUnit->pNext)
    {
        if (HasNode_00000001400E7DA0(pUnit, nId))
            return pUnit;
    }
    return nullptr;
}

// A roster member's relation changed: store it, and when the option is on and they turned hostile toward the player
// (with neither side already flagged), raise the hostility notice for them, then have the party panel rebuild its list.
// 0x0000000140101330
void sub_0000000140101330(Packet_1401014B0* pPacket)
{
    int nId = pPacket->nId;
    int nSelfId = -1;
    Unit_00000001400E7DA0* pUnit = FindUnit_00000001400E7DA0(nId);
    if (!pUnit)
        return;
    pUnit->nRelation = pPacket->nRelation;
    if (sub_0000000140823E40(sub_00000001400AA5C0()) == 1 && pUnit->nRelation == 2)
    {
        Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
        if (!pPlayer || !sub_0000000140132FE0(pUnit->nId, pPlayer->nId, 8))
        {
            int nUnitId = pUnit->nId;
            Unit* pSelf = sub_0000000140073B10(g_PlayerIndex);
            if (pSelf)
                nSelfId = pSelf->nId;
            if (!sub_0000000140132FE0(nSelfId, nUnitId, 8))
            {
                g_00000001419D50AC = 0x28;
                g_0000000141ED48EC = nId;
            }
        }
    }
    auto target = sub_00000001400649B0("artyPanelMessage", 0xaf640d4c86023fcfull);
    auto action = sub_00000001400649B0("ebuildList", 0xaf640f4c86024335ull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    if (g_0000000141EF6910)
    {
        using Dispatch = void(*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, &m);
    }
    if (m.data)
    {
        using Free = void(*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
        reinterpret_cast<Free>((*a)[4])(a, m.data);
    }
}
