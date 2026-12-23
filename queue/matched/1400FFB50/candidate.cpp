struct Node_00000001400E7DA0 { int nId; Node_00000001400E7DA0* pNext; };
struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;
    char pad4C[0x50 - 0x4C];
    int nVolume;                             // 0x50
    char pad54[0x78 - 0x54];
    Node_00000001400E7DA0* pNodes;
    char pad80[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;
};
extern Unit_00000001400E7DA0* g_0000000141ED4900;   // 0x0000000141ED4900

unsigned long long sub_00000001400649B0(const char*, unsigned long long);   // 0x00000001400649B0
void sub_00000001400E89A0();   // 0x00000001400E89A0

struct Message { unsigned long long target, action; void* data; bool flag; };
struct UI { void** table; };
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

#pragma pack(push, 1)
struct Packet_1400FFB50
{
    unsigned char nType;                    // 0x00
    int nId;                                // 0x01
    unsigned short nValue;                  // 0x05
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

// 0x00000001400FFB50
void sub_00000001400FFB50(Packet_1400FFB50* pPacket)
{
    int nId = pPacket->nId;
    unsigned short wValue = pPacket->nValue;
    Unit_00000001400E7DA0* pUnit = FindUnit_00000001400E7DA0(nId);
    if (!pUnit)
        return;
    pUnit->nVolume = (wValue & 0x8000) ? static_cast<int>(wValue) - 0x10000 : static_cast<int>(wValue);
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
