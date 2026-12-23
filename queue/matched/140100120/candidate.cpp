struct Node_00000001400E7DA0 { int nId; Node_00000001400E7DA0* pNext; };
struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;
    char pad4C[0x50 - 0x4C];
    char pad50[0x58 - 0x50];
    unsigned short n58;                      // 0x58
    unsigned short wPartyId;                      // 0x5A
    char pad5C[0x68 - 0x5C];
    int n68;                                 // 0x68
    char pad6C[0x78 - 0x6C];
    Node_00000001400E7DA0* pNodes;
    char pad80[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;
};
extern Unit_00000001400E7DA0* g_0000000141ED4900;   // 0x0000000141ED4900

unsigned long long sub_00000001400649B0(const char*, unsigned long long);   // 0x00000001400649B0
void sub_00000001400E89A0();   // 0x00000001400E89A0
void sub_0000000140115F60();   // 0x0000000140115F60

struct Message { unsigned long long target, action; void* data; bool flag; };
struct UI { void** table; };
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

#pragma pack(push, 1)
struct Packet_140100120
{
    unsigned char nType;                    // 0x00
    int nId;                                // 0x01
    unsigned short n5;                      // 0x05
    unsigned short n7;                      // 0x07
    unsigned short n9;                      // 0x09
    unsigned short nB;                      // 0x0B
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

// 0x0000000140100120
void sub_0000000140100120(Packet_140100120* pPacket)
{
    int nId = pPacket->nId;
    unsigned short n5 = pPacket->n5;
    unsigned short n7 = pPacket->n7;
    unsigned short nB = pPacket->nB;
    Unit_00000001400E7DA0* pUnit = FindUnit_00000001400E7DA0(nId);
    if (!pUnit)
        return;
    for (Node_00000001400E7DA0* pNode = pUnit->pNodes; pNode; pNode = pNode->pNext)
    {
        if (pNode->nId == nId)
            return;
    }
    pUnit->wPartyId = n5;
    pUnit->n58 = n7;
    pUnit->n68 = nB;
    sub_0000000140115F60();
    sub_00000001400E89A0();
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
