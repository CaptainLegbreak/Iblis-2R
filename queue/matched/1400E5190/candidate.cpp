struct Node_00000001400E7DA0 { int nId; Node_00000001400E7DA0* pNext; };
struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;
    char pad4C[0x5A - 0x4C];
    unsigned short wPartyId;   // 0x5A
    char pad5C[0x68 - 0x5C];
    int nDirty;                // 0x68
    char pad6C[0x78 - 0x6C];
    Node_00000001400E7DA0* pNodes;
    char pad80[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;
};
extern Unit_00000001400E7DA0* g_0000000141DE5628;   // 0x0000000141DE5628

unsigned long long sub_000000014005FAB0(const char*, unsigned long long);   // 0x000000014005FAB0
struct Unit { char pad0[8]; int nId; };
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314
struct Node_0000000140111770
{
    int n00;
    unsigned int dwFlags;                   // 0x04
};
Node_0000000140111770* sub_0000000140111770(int nId, int nOtherId);   // 0x0000000140111770

static inline  unsigned int  GetFlag_140111770(int nId, int nOtherId, int nFlag)
{
    Node_0000000140111770* pNode = sub_0000000140111770(nId, nOtherId);
    int nResult = 0; if (pNode) nResult = pNode->dwFlags & nFlag; return nResult;
}
struct Setting_0000000140093760;
Setting_0000000140093760* sub_00000001400999F0();   // 0x00000001400999F0
int sub_00000001407B2D20(void* pSetting);   // 0x00000001407B2D20
// iblis: differs this caller tests the returned int
extern int g_00000001418E60C8;   // 0x00000001418E60C8
extern int g_0000000141DE40FC;   // 0x0000000141DE40FC

struct Message { unsigned long long target, action; void* data; bool flag; };
struct UI { void** table; };
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

#pragma pack(push, 1)
struct Packet_1400E5320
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
    Unit_00000001400E7DA0* pUnit = g_0000000141DE5628;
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
// 0x00000001400E5190
void sub_00000001400E5190(Packet_1400E5320* pPacket)
{
    int nId = pPacket->nId;
    int nSelfId = -1;
    Unit_00000001400E7DA0* pUnit = FindUnit_00000001400E7DA0(nId);
    if (!pUnit)
        return;
    pUnit->nDirty = pPacket->nRelation;
    if (sub_00000001407B2D20(sub_00000001400999F0()) == 1 && pUnit->nDirty == 2)
    {
        Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
        if (!pPlayer || !GetFlag_140111770(pUnit->nId, pPlayer->nId, 8))
        {
            int nUnitId = pUnit->nId;
            Unit* pSelf = sub_000000014006B290(g_PlayerIndex);
            if (pSelf)
                nSelfId = pSelf->nId;
            if (!GetFlag_140111770(nSelfId, nUnitId, 8))
            {
                g_00000001418E60C8 = 0x28;
                g_0000000141DE40FC = nId;
            }
        }
    }
    auto target = sub_000000014005FAB0("artyPanelMessage", 0xaf640d4c86023fcfull);
    auto action = sub_000000014005FAB0("ebuildList", 0xaf640f4c86024335ull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    if (g_0000000141E076A8)
    {
        using Dispatch = void(*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, &m);
    }
    if (m.data)
    {
        using Free = void(*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
        reinterpret_cast<Free>((*a)[4])(a, m.data);
    }
}
